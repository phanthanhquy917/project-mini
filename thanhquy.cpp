#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <stack>
#include <fstream>
#include <sstream>
#include <climits>
#include <algorithm>

// ============================================================================
// PHẦN 1: CÁC CẤU TRÚC DỮ LIỆU NỀN TẢNG (STRUCTURES)
// ============================================================================

// 1. Cấu trúc đại diện cho một Cạnh (Tuyến đường nối giữa 2 địa điểm)
struct Edge {
    int destination;       // ID số nguyên của đỉnh đích (nơi con đường đi tới)
    int weight;            // Trọng số của cạnh (Khoảng cách con đường tính bằng mét)
    std::string streetName;// Tên hiển thị của con đường (ví dụ: "Ba Thang Hai")
};

// 2. Cấu trúc Node trong Min-Heap (Dùng riêng để quản lý các đỉnh trong Dijkstra)
struct HeapNode {
    int vertex;            // ID của địa điểm/đỉnh hiện tại
    int distance;          // Khoảng cách ngắn nhất tạm tính từ đỉnh nguồn xuất phát đến đỉnh này
};

// 3. LỚP TỰ ĐỊNH NGHĨA MIN-HEAP THỦ CÔNG (Thay thế hoàn toàn cho std::priority_queue)
// Mục tiêu: Luôn đẩy phần tử có 'distance' NHỎ NHẤT lên vị trí gốc (index 0) với chi phí O(1)
class CustomMinHeap {
private:
    std::vector<HeapNode> heap; // Mảng động lưu trữ các nút của cây nhị phân gần hoàn chỉnh

    // Phép toán vun cao (Up-Heapify): Đẩy nút mới lên trên nếu nó nhỏ hơn nút cha
    void heapifyUp(int index) {
        while (index > 0) { // Khi chưa chạm tới gốc (vị trí 0)
            int parent = (index - 1) / 2; // Công thức tìm chỉ số của nút cha trong mảng
            // Nếu khoảng cách tại nút hiện tại nhỏ hơn nút cha -> Vi phạm tính chất Min-Heap
            if (heap[index].distance < heap[parent].distance) {
                std::swap(heap[index], heap[parent]); // Hoán vị nút hiện tại với nút cha
                index = parent; // Tiếp tục kiểm tra ngược lên từ vị trí nút cha mới đổi
            }
            else {
                break; // Nếu đã lớn hơn hoặc bằng cha, dừng lại vì cây đã cân bằng
            }
        }
    }

    // Phép toán vun thấp (Down-Heapify): Hạ nút gốc xuống dưới nếu nó lớn hơn các nút con
    void heapifyDown(int index) {
        int size = heap.size(); // Lấy tổng số lượng phần tử hiện tại trong heap
        while (2 * index + 1 < size) { // Vòng lặp chạy khi nút hiện tại vẫn còn ít nhất 1 con bên trái
            int leftChild = 2 * index + 1;  // Công thức tìm chỉ số con bên trái
            int rightChild = 2 * index + 2; // Công thức tìm chỉ số con bên phải
            int smallest = index;           // Tạm thời coi nút hiện tại có distance nhỏ nhất

            // Nếu con bên trái tồn tại và có distance nhỏ hơn nút 'smallest' hiện tại
            if (heap[leftChild].distance < heap[smallest].distance) {
                smallest = leftChild; // Cập nhật vị trí nhỏ nhất là con bên trái
            }
            // Nếu con bên phải tồn tại và có distance nhỏ hơn nút 'smallest' hiện tại
            if (rightChild < size && heap[rightChild].distance < heap[smallest].distance) {
                smallest = rightChild; // Cập nhật vị trí nhỏ nhất là con bên phải
            }

            // Nếu nút nhỏ nhất không còn là chính nó -> Cần hoán vị để đưa giá trị nhỏ lên trên
            if (smallest != index) {
                std::swap(heap[index], heap[smallest]); // Đổi chỗ nút hiện tại với nút con nhỏ nhất
                index = smallest; // Tiếp tục kiểm tra và hạ thấp xuống vị trí mới đổi
            }
            else {
                break; // Cây đã thỏa mãn tính chất Min-Heap, dừng vòng lặp
            }
        }
    }

public:
    // Kiểm tra xem Heap có trống không
    bool empty() const { return heap.empty(); }

    // Thêm một nút mới vào Heap
    void push(HeapNode node) {
        heap.push_back(node);       // Bước 1: Thêm nút mới vào cuối mảng động
        heapifyUp(heap.size() - 1); // Bước 2: Vun cao từ vị trí cuối để tái cân bằng cây
    }

    // Lấy phần tử nhỏ nhất (nằm ở gốc index 0) nhưng không xóa
    HeapNode top() {
        return heap[0];
    }

    // Xóa phần tử nhỏ nhất ra khỏi Heap
    void pop() {
        if (heap.empty()) return;
        heap[0] = heap.back(); // Bước 1: Đè phần tử cuối cùng ở đáy mảng lên thay thế nút gốc
        heap.pop_back();       // Bước 2: Xóa bỏ phần tử cuối cùng thừa ra ở đáy mảng
        heapifyDown(0);        // Bước 3: Vun thấp từ gốc (0) xuống để thiết lập lại trật tự cây
    }
};

// ============================================================================
// PHẦN 2: LỚP QUẢN LÝ ĐỒ THỊ BẢN ĐỒ (MAPGRAPH)
// ============================================================================
class MapGraph {
private:
    int numVertices;                           // Lưu tổng số lượng địa điểm (đỉnh) có trên bản đồ
    std::vector<std::string> vertexNames;     // Mảng lưu Tên Địa Điểm: Mảng[ID_Số_Nguyên] = "Tên_Chữ"
    std::vector<std::vector<Edge>> adjList;   // Danh sách kề: adjList[u] chứa danh sách các con đường nối từ u

    // Hàm nội bộ: Chuyển đổi từ Tên dạng Chữ sang Số ID tương ứng để tính toán thuật toán
    int getVertexId(const std::string& name) const {
        for (int i = 0; i < numVertices; ++i) {
            if (vertexNames[i] == name) return i; // Trả về chỉ số i nếu trùng tên
        }
        return -1; // Trả về -1 nếu địa điểm này chưa từng tồn tại trên bản đồ
    }

public:
    MapGraph() : numVertices(0) {} // Khởi tạo đồ thị trống ban đầu chưa có đỉnh nào

    // Thêm một địa điểm (quận/nút giao) mới vào hệ thống
    void addLocation(const std::string& name) {
        if (getVertexId(name) != -1) return; // Nếu địa điểm đã có rồi thì bỏ qua không thêm trùng
        vertexNames.push_back(name);         // Đẩy tên vào mảng ánh xạ tên
        adjList.push_back(std::vector<Edge>()); // Tạo một hàng trống trong danh sách kề cho đỉnh mới này
        numVertices++;                       // Tăng tổng số lượng đỉnh của đồ thị lên 1
    }

    // Thiết lập một tuyến đường nối hai chiều giữa src và dest
    void addRoute(const std::string& src, const std::string& dest, int weight, const std::string& street) {
        addLocation(src);  // Đảm bảo tên điểm đi đã được khởi tạo trong hệ thống
        addLocation(dest); // Đảm bảo tên điểm đến đã được khởi tạo trong hệ thống
        int u = getVertexId(src);  // Lấy ID số nguyên của điểm đi
        int v = getVertexId(dest); // Lấy ID số nguyên của điểm đến

        // Vì đồ thị vô hướng (đường 2 chiều thông suốt) nên nạp quan hệ vào cả 2 danh sách kề u và v
        adjList[u].push_back({ v, weight, street }); // u kết nối tới v
        adjList[v].push_back({ u, weight, street }); // v kết nối tới u
    }

    // Đọc và phân tích cú pháp từ file văn bản bên ngoài vào cấu trúc đồ thị
    bool loadMapFromFile(const std::string& filename) {
        std::ifstream file(filename); // Mở luồng đọc file
        if (!file.is_open()) return false; // Thất bại nếu file không tồn tại hoặc lỗi quyền đọc

        adjList.clear();     // Reset toàn bộ bộ nhớ cũ của danh sách kề
        vertexNames.clear(); // Reset mảng lưu tên cũ
        numVertices = 0;     // Đưa số lượng đỉnh về 0 để nạp mới hoàn toàn

        std::string line;
        while (std::getline(file, line)) { // Đọc từng dòng một của file cho đến hết
            if (line.empty() || line[0] == '#') continue; // Bỏ qua nếu là dòng trống hoặc dòng ghi chú (comment)
            std::stringstream ss(line); // Đưa dòng vừa đọc vào luồng chuỗi phân tách
            std::string src, dest, street, weightStr;
            int weight;

            // Cắt chuỗi theo định dạng dấu phẩy: [Điểm đi],[Điểm đến],[Khoảng cách],[Tên đường]
            if (std::getline(ss, src, ',') && std::getline(ss, dest, ',') &&
                std::getline(ss, weightStr, ',') && std::getline(ss, street)) {
                weight = std::stoi(weightStr); // Đổi chuỗi số sang số nguyên int kí tự
                addRoute(src, dest, weight, street); // Gọi hàm thêm con đường vào danh sách kề
            }
        }
        file.close(); // Đóng file sau khi đọc xong
        return true;  // Trả về thành công
    }

    // Hiển thị trực quan toàn bộ các đỉnh và các cạnh kề của chúng ra màn hình console
    void displayMap() const {
        std::cout << "\n--- DANH SACH KET NOI BAN DO ---\n";
        for (int i = 0; i < numVertices; ++i) { // Duyệt qua từng địa điểm ID từ 0 đến n-1
            std::cout << "[" << vertexNames[i] << "] ket noi toi:\n";
            for (const auto& edge : adjList[i]) { // Duyệt qua tất cả các con đường lưu trong danh sách kề của đỉnh i
                std::cout << "  -> " << vertexNames[edge.destination]
                    << " (Duong: " << edge.streetName << ", KC: " << edge.weight << "m)\n";
            }
        }
    }

    // CHỨC NĂNG 3: Tìm đường ngắn nhất bằng DIJKSTRA (Ứng dụng CustomMinHeap + Stack)
    void findShortestPathDijkstra(const std::string& startLoc, const std::string& endLoc) const {
        int start = getVertexId(startLoc); // Lấy mã số ID điểm xuất phát
        int end = getVertexId(endLoc);     // Lấy mã số ID điểm đích đến

        if (start == -1 || end == -1) {
            std::cout << "Loi: Dia diem khong ton tai tren ban do!\n";
            return;
        }

        // Khởi tạo các mảng bổ trợ thuật toán phục vụ lưu trạng thái tối ưu
        std::vector<int> dist(numVertices, INT_MAX); // Mảng dist[i] lưu khoảng cách ngắn nhất từ start -> i, mặc định vô cùng (INT_MAX)
        std::vector<int> parent(numVertices, -1);      // Mảng parent[i] lưu đỉnh đứng ngay trước i để phục vụ truy vết ngược lộ trình
        std::vector<std::string> pathStreet(numVertices, ""); // Lưu tên con đường kết nối giữa nút cha và nút con tương ứng

        CustomMinHeap minHeap; // Khởi tạo đối tượng Min-Heap thủ công vừa tự viết ở trên

        dist[start] = 0;          // Khoảng cách bắt đầu từ gốc tới chính nó luôn bằng 0
        minHeap.push({ start, 0 }); // Đẩy nút xuất phát vào Heap để bắt đầu chu trình tối ưu

        while (!minHeap.empty()) {
            int u = minHeap.top().vertex;   // Bước 1: Trích xuất lấy ID đỉnh u có khoảng cách nhỏ nhất tạm tính ra xét
            int d = minHeap.top().distance; // Lấy giá trị khoảng cách d của đỉnh đó
            minHeap.pop();                  // Xóa đỉnh u này khỏi hàng đợi ưu tiên

            if (d > dist[u]) continue; // Nếu giá trị d lấy ra lớn hơn dist[u] hiện tại, chứng tỏ đỉnh này đã tối ưu xong từ lượt khác -> bỏ qua
            if (u == end) break;       // Tối ưu hóa: Nếu đỉnh lấy ra chính là Đích cần tìm -> Ngắt thuật toán sớm vì đã tìm thấy đường ngắn nhất

            // Duyệt toàn bộ các tuyến đường kề (các đỉnh v kết nối trực tiếp) với u
            for (const auto& edge : adjList[u]) {
                int v = edge.destination; // ID của điểm kề v
                int weight = edge.weight; // Chiều dài con đường nối u -> v

                // Kỹ thuật THƯ GIÃN CẠNH (Relaxation): Nếu đi vòng qua u giúp quãng đường tới v ngắn hơn đi trực tiếp cũ
                if (dist[u] + weight < dist[v]) {
                    dist[v] = dist[u] + weight; // Cập nhật lại giá trị khoảng cách ngắn hơn mới tìm được cho v
                    parent[v] = u;              // Đánh dấu u chính là trạm trung chuyển đứng trước v
                    pathStreet[v] = edge.streetName; // Lưu lại tên đường của đoạn u -> v này
                    minHeap.push({ v, dist[v] }); // Đẩy v cùng khoảng cách tối ưu mới vào Heap để tiếp tục loang tiếp
                }
            }
        }

        if (dist[end] == INT_MAX) { // Nếu duyệt hết map mà khoảng cách tới đích vẫn là vô cùng -> Không có đường nối
            std::cout << "Khong co duong di tu " << startLoc << " den " << endLoc << "\n";
            return;
        }

        std::cout << "\n[KET QUA DIJKSTRA] Quang duong ngan nhat: " << dist[end] << " met.\n";

        // ỨNG DỤNG CỦA STACK (LIFO): Vì mảng parent lưu vết từ Đích lùi về Gốc, ta đẩy vào Stack để đảo chiều in ra
        std::stack<int> pathStack;
        int curr = end;
        while (curr != -1) {
            pathStack.push(curr); // Push lần lượt: Đích -> ... -> Trạm trung gian -> Gốc vào Stack
            curr = parent[curr];  // Lùi về nút cha đứng trước
        }

        std::cout << "Lo trinh chi tiet: ";
        while (!pathStack.empty()) {
            int node = pathStack.top(); // Lấy phần tử ở đỉnh Stack (bây giờ sẽ ra theo thứ tự xuôi: Gốc -> Đích)
            pathStack.pop();
            std::cout << vertexNames[node]; // In tên địa điểm dạng chữ ra màn hình
            if (!pathStack.empty()) {
                int nextNode = pathStack.top(); // Xem đỉnh kế tiếp để lấy tên đường nằm ở giữa 2 chặng
                std::cout << " --(" << pathStreet[nextNode] << ")--> ";
            }
        }
        std::cout << "\n";
    }

    // CHỨC NĂNG 4: Tìm đường qua ít giao lộ nhất bằng BFS (Ứng dụng Queue loang tầng + Stack đảo chuỗi)
    void findFewestIntersectionsBFS(const std::string& startLoc, const std::string& endLoc) const {
        int start = getVertexId(startLoc);
        int end = getVertexId(endLoc);

        if (start == -1 || end == -1) {
            std::cout << "Loi: Dia diem khong ton tai!\n";
            return;
        }

        std::vector<bool> visited(numVertices, false); // Mảng boolean đánh dấu đỉnh đã từng được xử lý hay chưa
        std::vector<int> parent(numVertices, -1);      // Mảng lưu vết để in lộ trình tương tự Dijkstra
        std::queue<int> q;                             // Cấu trúc dữ liệu Hàng đợi (Queue) - Vào trước ra trước (FIFO)

        visited[start] = true; // Đánh dấu đỉnh gốc đã thăm
        q.push(start);         // Đẩy đỉnh gốc vào hàng đợi để làm hạt nhân loang tầng đầu tiên

        bool found = false;
        while (!q.empty()) {
            int u = q.front(); // Lấy phần tử nằm ở đầu hàng đợi ra xử lý
            q.pop();

            if (u == end) {
                found = true;
                break; // Vì BFS loang đều ra xa theo số cạnh (số giao lộ) tăng dần, nên cứ gặp đích trước là chắc chắn ít giao lộ nhất
            }

            for (const auto& edge : adjList[u]) {
                int v = edge.destination;
                if (!visited[v]) { // Chỉ xử lý các điểm kề v chưa từng được đặt chân tới
                    visited[v] = true; // Đánh dấu đã thăm v luôn để các nút tầng sau không duyệt trùng vào nữa
                    parent[v] = u;     // Lưu vết cha đứng trước của v là u
                    q.push(v);         // Đẩy v vào cuối hàng đợi để chờ đến lượt duyệt tầng tiếp theo
                }
            }
        }

        if (!found) {
            std::cout << "Khong tim thay duong di!\n";
            return;
        }

        // Dùng Stack tái đảo chuỗi kết quả thu được từ mảng parent (tương tự hàm trên)
        std::stack<int> pathStack;
        int curr = end;
        while (curr != -1) {
            pathStack.push(curr);
            curr = parent[curr];
        }

        std::cout << "\n[KET QUA BFS] Di qua it diem chuyen huong nhat (So chang: " << pathStack.size() - 1 << "):\n";
        while (!pathStack.empty()) {
            std::cout << vertexNames[pathStack.top()];
            pathStack.pop();
            if (!pathStack.empty()) std::cout << " -> ";
        }
        std::cout << "\n";
    }

    // CHỨC NĂNG 6: Tìm các vùng có thể tiếp cận bằng DFS KHỬ ĐỆ QUY (Ứng dụng Stack tự tạo để làm chủ bộ nhớ)
    void findAllReachableDFS(const std::string& startLoc) const {
        int start = getVertexId(startLoc);
        if (start == -1) {
            std::cout << "Dia diem khong hop le!\n";
            return;
        }

        std::vector<bool> visited(numVertices, false);
        std::stack<int> s; // ĐIỂM SÁNG: Tự tạo cấu trúc Stack thủ công trên RAM để khử đệ quy, triệt tiêu lỗi tràn bộ nhớ (Stack Overflow)

        s.push(start);         // Đẩy phần tử bắt đầu vào Stack
        visited[start] = true; // Đánh dấu đã thăm

        std::cout << "\nCac dia diem co the di toi tu [" << startLoc << "]: ";
        bool hasTarget = false;

        while (!s.empty()) {
            int u = s.top(); // Lấy giá trị ở trên đỉnh của ngăn xếp (LIFO)
            s.pop();         // Loại bỏ phần tử đó ra khỏi ngăn xếp

            if (u != start) { // Không in ra điểm xuất xuất phát ban đầu, chỉ in các điểm có thể đi tới thêm
                std::cout << vertexNames[u] << " | ";
                hasTarget = true;
            }

            // Đi sâu xuống đồ thị bằng cách duyệt các đỉnh kề v của u
            for (const auto& edge : adjList[u]) {
                int v = edge.destination;
                if (!visited[v]) {
                    visited[v] = true; // Đánh dấu đã chạm tới đỉnh v
                    s.push(v);         // Đẩy v vào ngăn xếp Stack để ở vòng lặp sau hệ thống sẽ ưu tiên pop v ra trước (đi sâu tiếp tục)
                }
            }
        }
        if (!hasTarget) std::cout << "(Khong co dia diem nao khac lien ket)";
        std::cout << "\n";
    }

    // CHỨC NĂNG 7: Kiểm tra tính liên thông của bản đồ (Ứng dụng Queue loang đếm tổng số đỉnh chạm tới)
    bool isMapDisconnected() const {
        if (numVertices == 0) return false; // Bản đồ rỗng coi như không lỗi
        std::vector<bool> visited(numVertices, false);
        std::queue<int> q;

        q.push(0);         // Chọn bừa đỉnh số 0 làm điểm xuất phát loang thử nghiệm
        visited[0] = true; // Đánh dấu đỉnh số 0 đã thăm
        int count = 1;     // Biến đếm số lượng nút mạng kết nối thông suốt được với nhau

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            for (const auto& edge : adjList[u]) {
                int v = edge.destination;
                if (!visited[v]) {
                    visited[v] = true;
                    count++; // Tăng biến đếm lên 1 đơn vị khi chạm tới một nút giao thông mới thành công
                    q.push(v); // Đẩy vào Queue để loang tiếp sang các nhánh xung quanh của v
                }
            }
        }
        // So sánh: Nếu tổng số đỉnh đếm được sau khi loang (count) mà nhỏ hơn tổng số nút thực tế của map (numVertices)
        // Nghĩa là có vùng bị cô lập hoàn toàn, thuật toán không thể chạm tới được -> Đồ thị bị mất liên thông (Trả về true)
        return count != numVertices;
    }
};

// ============================================================================
// PHẦN 3: GIAO DIỆN ĐIỀU KHIỂN CHƯƠNG TRÌNH CONSOLE (MAIN INTERFACE)
// ============================================================================

void displayMenu() {
    std::cout << "\n=============================================\n";
    std::cout << "     MINI GOOGLE MAPS - HE THONG CLI DAN DUNG \n";
    std::cout << "=============================================\n";
    std::cout << "1. Tai ban do du lieu duong di (tu file map.txt)\n";
    std::cout << "2. Hien thi danh sach ket noi mang luoi giao thong\n";
    std::cout << "3. Tìm duong NGAN NHAT (Dijkstra - Toi uu khoang cach)\n";
    std::cout << "4. Tìm duong QUA IT GIAO LO NHAT (BFS - Tranh re nhieu)\n";
    std::cout << "5. Them dia diem hoac tuyen duong moi\n";
    std::cout << "6. Kiem tra cac vung tiep can duoc tu mot diem (DFS)\n";
    std::cout << "7. Kiem tra tinh toan ven cua ban do (Co bi ngat mach khong)\n";
    std::cout << "0. Thoat ung dung\n";
    std::cout << "Lua chon cua ban: ";
}

int main() {
    MapGraph googleMap; // Khởi tạo thực thể bản đồ điều khiển chính
    int choice;
    std::string src, dest, street, filename = "map.txt";
    int weight;

    // Tự động kiểm tra và sinh file dữ liệu text mẫu nhanh nếu file chưa tồn tại trên ổ đĩa máy tính
    std::ofstream out(filename, std::ios::ios_base::in | std::ios::ios_base::out | std::ios::ios_base::app);
    if (out.tellp() == 0) { // Nếu dung lượng file bằng 0 byte
        out << "Quan1,Quan3,500,NguyenThienThuat\nQuan3,Quan10,1200,BaThangHai\nQuan1,Quan4,800,KhanhHoi\nQuan4,Quan7,2000,NguyenVanLinh\nQuan10,Quan7,1500,NguyenThiThap\n";
    }
    out.close(); // Đóng luồng sinh file ghi mẫu

    do {
        displayMenu(); // Gọi in giao diện Menu lựa chọn chức năng

        // Kỹ thuật bẫy lỗi nhập sai (Input Validation): Ngăn chặn vòng lặp vô hạn nếu người dùng gõ nhầm kí tự chữ thay vì số
        if (!(std::cin >> choice)) {
            std::cout << "Vui long nhap so hop le!\n";
            std::cin.clear(); // Xóa cờ báo lỗi trạng thái của luồng nhập cin
            std::cin.ignore(INT_MAX, '\n'); // Loại bỏ toàn bộ các kí tự rác đang kẹt trong bộ đệm nhập
            continue; // Quay trở lại vòng lặp menu từ đầu
        }

        switch (choice) {
        case 1:
            if (googleMap.loadMapFromFile(filename)) {
                std::cout << "Da tai du lieu ban do tu file '" << filename << "' thanh cong!\n";
            }
            else {
                std::cout << "Loi: Khong tim thay file '" << filename << "'!\n";
            }
            break;
        case 2:
            googleMap.displayMap();
            break;
        case 3:
            std::cout << "Nhap diem di: "; std::cin >> src;
            std::cout << "Nhap diem den: "; std::cin >> dest;
            googleMap.findShortestPathDijkstra(src, dest);
            break;
        case 4:
            std::cout << "Nhap diem di: "; std::cin >> src;
            std::cout << "Nhap diem den: "; std::cin >> dest;
            googleMap.findFewestIntersectionsBFS(src, dest);
            break;
        case 5:
            std::cout << "Nhap diem xuat phat: "; std::cin >> src;
            std::cout << "Nhap diem den: "; std::cin >> dest;
            std::cout << "Nhap khoang cach (met): "; std::cin >> weight;
            std::cin.ignore(); // Xóa bỏ ký tự xuống dòng '\n' còn sót lại sau lệnh cin trước đó trước khi đọc getline
            std::cout << "Nhap ten tuyen duong: "; std::getline(std::cin, street);
            googleMap.addRoute(src, dest, weight, street);
            std::cout << "Them tuyen duong thanh cong!\n";
            break;
        case 6:
            std::cout << "Nhap dia diem bat dau quet DFS: "; std::cin >> src;
            googleMap.findAllReachableDFS(src);
            break;
        case 7:
            if (googleMap.isMapDisconnected()) {
                std::cout << "[CANH BAO] Ban do bi NGAT KET NOI! Co khu vuc biet lap khong the toi duoc.\n";
            }
            else {
                std::cout << "[AN TOAN] Ban do thong suot hoan toan. Moi diem deu co the di toi nhau.\n";
            }
            break;
        case 0:
            std::cout << "Cam on ban da su dung Mini Google Maps CLI!\n";
            break;
        default:
            std::cout << "Lua chon sai, vui long thu lai.\n";
        }
    } while (choice != 0); // Vòng lặp tiếp diễn cho tới khi người dùng chọn phím 0 để thoát hẳn chương trình

    return 0; // Kết thúc hàm main, trả mã trạng thái vận hành hệ thống an toàn về hệ điều hành máy tính
}