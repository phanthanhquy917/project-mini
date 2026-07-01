# 🗺️ Mini Google Maps - CLI Navigation System

[![C++](https://img.shields.io/badge/Language-C%2B%2B11%20%2F%20C%2B%2B14%20%2F%20C%2B%2B17-blue.svg)](https://en.cppreference.com/)
[![Data Structures](https://img.shields.io/badge/DSA-Custom%20Min--Heap%20%7C%20Graph%20%7C%20Stack%20%7C%20Queue-orange.svg)]()
[![License](https://img.shields.io/badge/License-MIT-green.svg)](https://opensource.org/licenses/MIT)

Một ứng dụng mô phỏng **Hệ thống bản đồ số (Mini Google Maps)** chạy trên nền tảng Console (CLI). Dự án tập trung vào việc tối ưu hóa cấu trúc dữ liệu đồ thị (Graph) và triển khai các thuật toán nền tảng của môn **Cấu trúc dữ liệu & Giải thuật (DSA)** nhằm tìm kiếm lộ trình thông minh giữa các địa điểm trong thành phố.

---

## 🚀 Tính Năng Nổi Bật

*   **Tự chủ công nghệ cấu trúc dữ liệu**: Triển khai cấu trúc **Min-Heap thủ công (`CustomMinHeap`)** từ đầu để quản lý hàng đợi ưu tiên cho Dijkstra với độ phức tạp $O(\log N)$, hoàn toàn không phụ thuộc vào `std::priority_queue`.
*   **Tối ưu hóa khoảng cách (Dijkstra)**: Tìm tuyến đường ngắn nhất tính bằng mét giữa 2 địa điểm bất kỳ, hỗ trợ ngắt thuật toán sớm khi tìm thấy đích để tăng tốc độ xử lý.
*   **Tối ưu hóa hành trình (BFS)**: Tìm lộ trình đi qua **ít giao lộ nhất** (ít điểm chuyển hướng nhất), phù hợp cho việc lái xe tránh đường rẽ rắc rối.
*   **Phân tích phân vùng mạng lưới (DFS Khử đệ quy)**: Quét toàn bộ các địa điểm có thể tiếp cận được từ một vị trí bằng `std::stack` thủ công nhằm triệt tiêu hoàn toàn rủi ro tràn bộ nhớ hệ thống (**Stack Overflow**).
*   **Kiểm tra tính toàn vẹn (Connectivity Check)**: Tự động phát hiện xem bản đồ có bị ngắt mạch (xuất hiện vùng biệt lập) hay không.
*   **Quản lý dữ liệu động**: Đọc/ghi cấu trúc mạng lưới giao thông từ file cấu hình `map.txt`.

---

## 🛠️ Kiến Trúc Dữ Liệu & Giải Thuật Triển Khai

| Cấu trúc / Giải thuật | Thành phần triển khai | Mục đích & Ý nghĩa kỹ thuật |
| :--- | :--- | :--- |
| **Graph (Đồ thị)** | `std::vector<std::vector<Edge>>` | Biểu diễn mạng lưới giao thông vô hướng bằng **Danh sách kề**. |
| **Min-Heap tự code** | `CustomMinHeap` (Up/Down-Heapify) | Đảm bảo lấy ra đỉnh có khoảng cách nhỏ nhất với chi phí $O(1)$ và cập nhật cây mất $O(\log N)$. |
| **Dijkstra Algorithm** | `findShortestPathDijkstra()` | Tìm đường ngắn nhất dựa trên trọng số (Khoảng cách mét). |
| **BFS (Breadth-First Search)**| `findFewestIntersectionsBFS()` | Loang theo tầng bằng `std::queue` để tối ưu số cạnh đi qua. |
| **DFS (Depth-First Search)** | `findAllReachableDFS()` | Sử dụng `std::stack` trên RAM để duyệt sâu khử đệ quy. |
| **Truy vết lộ trình** | `std::stack` | Ứng dụng tính chất **LIFO** để đảo chuỗi mảng `parent` từ Đích về Gốc. |

---

## 🗂️ Định Dạng File Dữ Liệu (`map.txt`)

Hệ thống tự động nạp bản đồ thông qua file văn bản có định dạng CSV đơn giản:
```csv
[Điểm xuất phát],[Điểm đến],[Khoảng cách (mét)],[Tên con đường]
