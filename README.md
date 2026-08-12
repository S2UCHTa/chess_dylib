# ♟️ Chess Dynamic Library (chess_dylib)

Một thư viện động (`.dylib`) chuyên nghiệp cho macOS/iOS viết bằng C, cung cấp các hàm tiện ích về cờ vua như khởi tạo bàn cờ, in bàn cờ, đánh giá vật chất, phát hiện tấn công, và tìm nước ăn quân tốt nhất.

---

## 📁 Cấu trúc dự án

```
chess_dylib/
├── chess_dylib.h    # Header - khai báo API & macro export/import
├── chess_dylib.c    # Source - cài đặt tất cả hàm + constructor/destructor
├── main.c           # Test client - load .dylib động bằng dlopen/dlsym/dlclose
├── Makefile         # Build script
└── README.md        # Tài liệu này
```

---

## 🔧 Yêu cầu

- **macOS**: Xcode Command Line Tools (bao gồm `clang`, `make`)
  ```bash
  xcode-select --install
  ```
- **Linux** (nếu muốn build `.so`): `gcc`, `make`
- **iOS**: Build chéo với SDK iOS (xem phần iOS bên dưới)

---

## 🚀 Cách build

### 1. Build toàn bộ (dylib + test client)

```bash
make
```

Kết quả:
- `libchess.dylib` — thư viện động
- `test_chess` — chương trình test

### 2. Chỉ build thư viện

```bash
make lib
```

### 3. Build và chạy test

```bash
make test
```

### 4. Dọn dẹp

```bash
make clean
```

---

## 📝 API Export

| Hàm | Mô tả |
|-----|-------|
| `hello_dylib()` | In thông báo chào mừng |
| `add_numbers(a, b)` | Cộng hai số |
| `library_version()` | Trả về version chuỗi |
| `chess_init_board(&board)` | Khởi tạo bàn cờ vị trí bắt đầu |
| `chess_print_board(&board)` | In bàn cờ ra stdout |
| `chess_get_piece(&board, row, col)` | Lấy quân cờ tại ô |
| `chess_get_color_of_piece(piece)` | Lấy màu của quân |
| `chess_get_type_of_piece(piece)` | Lấy loại quân |
| `chess_get_piece_value(type)` | Giá trị vật chất (P=1, N=3, B=3, R=5, Q=9) |
| `chess_evaluate_material(&board)` | Chênh lệch vật chất (Trắng - Đen) |
| `chess_is_square_attacked(&board, row, col, color)` | Kiểm tra ô bị tấn công không |
| `chess_find_best_capture(&board, side, &move)` | Tìm quân ăn cao nhất cho bên |

---

## 📦 Cách load thư viện động

### Cách 1: Sử dụng `dlopen` / `dlsym` / `dlclose` trong mã nguồn

Xem `main.c` — tải thư viện tại runtime, lấy con trỏ hàm, gọi và đóng:

```c
void *handle = dlopen("./libchess.dylib", RTLD_NOW);
hello_dylib_fn hello = (hello_dylib_fn)dlsym(handle, "hello_dylib");
hello();
dlclose(handle);
```

### Cách 2: Tiêm bằng biến môi trường `DYLD_INSERT_LIBRARIES` (macOS)

Biến môi trường `DYLD_INSERT_LIBRARIES` cho phép macOS nạp thư viện động vào một tiến trình bất kỳ trước khi nó chạy. Hàm `constructor` sẽ tự động được gọi.

```bash
# Trên macOS
DYLD_INSERT_LIBRARIES=./libchess.dylib ./some_program

# Với nhiều thư viện, ngăn cách bằng dấu hai chấm
DYLD_INSERT_LIBRARIES=./libchess.dylib:/path/to/other.dylib ./some_program
```

> ⚠️ **Lưu ý quan trọng về security**:
> - Từ macOS 10.14+ (Mojave), Apple hạn chế `DYLD_INSERT_LIBRARIES` đối với các binary có ký hiệu `__RESTRICT,__restrict` hoặc được signed với entitlements chống inject. Đây là tính năng bảo mật của Apple.
> - Kiểm tra xem binary có bị hạn chế không bằng `otool -l binary | grep __RESTRICT`.
> - Chỉ dùng cho các ứng dụng bạn sở hữu hoặc có quyền thử nghiệm — không tiêm vào ứng dụng của người khác.

---

## 📦 Constructor & Destructor

File `chess_dylib.c` định nghĩa:

```c
__attribute__((constructor)) static void chess_dylib_constructor(void)
__attribute__((destructor))  static void chess_dylib_destructor(void)
```

| Hook | Kích hoạt khi |
|------|---------------|
| `constructor` | Thư viện được **load** vào bộ nhớ (qua `dlopen`, `DYLD_INSERT_LIBRARIES`, hoặc link tĩnh) |
| `destructor` | Thư viện bị **unload** hoặc tiến trình kết thúc |

Khi chạy test, bạn sẽ thấy:

```
[chess_dylib] Library loaded (constructor fired).
[chess_dylib] Library unloaded (destructor fired).
```

---

## 🍎 Build cho iOS (arm64)

Để build cho thiết bị iOS thật cần SDK của Xcode:

```bash
# Build cho device (arm64)
xcrun --sdk iphoneos clang -arch arm64 \
    -isysroot $(xcrun --sdk iphoneos --show-sdk-path) \
    -dynamiclib -o libchess-ios.dylib chess_dylib.c

# Build cho simulator (arm64 hoặc x86_64)
xcrun --sdk iphonesimulator clang -arch arm64 \
    -dynamiclib -o libchess-sim.dylib chess_dylib.c
```

> ⚠️ **Giấy phép**: Chỉ dùng dylib này trên **đúng ứng dụng hoặc thiết bị của bạn** cho mục đích học tập, nghiên cứu, development. Việc tiêm vào ứng dụng của bên thứ ba vi phạm điều khoản sử dụng là **bất hợp pháp và không được khuyến khích**.

---

## ▶️ Chạy test client

```bash
make test
```

Kết quả mong đợi (trên macOS):

```text
=== Chess Dylib Test Client ===
Loading library: ./libchess.dylib
[chess_dylib] Library loaded (constructor fired).
[OK] Library loaded successfully.

[OK] All symbols resolved.

--- Basic Functions ---
Hello from chess_dylib (dynamic library)!
add_numbers(5, 7) = 12
Library version: 1.0.0

--- Chess Board ---
Board initialized.

--- Board Display ---
    a  b  c  d  e  f  g  h
  +------------------------+
8 | r  n  b  q  k  b  n  r | 8
7 | p  p  p  p  p  p  p  p | 7
...
1 | R  N  B  Q  K  B  N  R | 1
  +------------------------+
    a  b  c  d  e  f  g  h

--- Material Evaluation ---
Material balance (White - Black): 0

--- Attack Detection ---
Is f3 attacked by White? YES

--- Best Capture Search ---
No capture available in starting position (expected).

--- Capture Scenario ---
White's best capture: from (4,3) to (3,4)
(Expected: white pawn d4 captures black pawn e5)

--- Unloading Library ---
[chess_dylib] Library unloaded (destructor fired).
[OK] Library unloaded successfully.

=== Test Complete ===
```

---

## 💡 Mở rộng & Ý tưởng phát triển

Thư viện này là nền tảng bạn có thể mở rộng thêm:

- **Move generator** đầy đủ (nhập thành, en passant, phong cấp)
- **Legal move validation** (kiểm tra chiếu vua)
- **Minimax + Alpha-Beta pruning** cho AI cờ vua
- **Zobrist hashing** cho bảng bám bít nhanh
- **Open book** / endgame tablebase tích hợp
- Tích hợp **Stockfish** (GPL-licensed) làm engine phân tích

---

## 📌 Giấy phép

Mã nguồn dự án này được cung cấp cho mục đích **học tập và nghiên cứu**. Khi sử dụng hãy tôn trọng luật bản quyền và điều khoản của các bên thứ ba.