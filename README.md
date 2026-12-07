# MyOS

MyOS là hệ điều hành thử nghiệm 32-bit x86, khởi động qua BIOS và hiện chạy ở
kernel mode. README này ghi trạng thái triển khai hiện tại cùng lộ trình tiếp theo.

## Build và chạy

Yêu cầu: GNU Make, GCC hỗ trợ tạo mã 32-bit, NASM, GNU binutils và QEMU
(`qemu-system-i386`).

```sh
make
make libk
make run
make inspect
make clean
```

`make` tạo ảnh đĩa tại `build/os.img`; `make run` build ảnh nếu cần rồi khởi chạy
ảnh đó bằng QEMU. `make libk` build thư viện hỗ trợ kernel tại `build/libk.a`.

## Giai đoạn 1 — Boot & Kernel Foundation
Phần lớn đã hoàn thành
- [x] BIOS Bootloader — Stage 1
- [x] BIOS Bootloader — Stage 2
- [x] Kernel Loading
- [x] GDT
- [x] Protected Mode
- [x] Kernel Entry (_start)
- [x] Stack Initialization
- [x] BSS Initialization
- [x] Linker Script
- [x] IDT
- [x] CPU Exception Handlers
- [x] PIC 8259
- [x] IRQ Handling
- [x] PIT Timer
- [x] Keyboard Driver cơ bản
Mục tiêu: Kernel khởi động được, xử lý interrupt và giao tiếp phần cứng cơ bản.
## Giai đoạn 2 — Memory Management
Đang triển khai
### 2.1 Physical Memory Management (PMM)
- [x] BIOS E820 Memory Map
- [x] Memory Region Classification
- [x] Bitmap Allocator
- [x] Mark Page Used / Free
- [x] Allocate Physical Page
- [x] Free Physical Page
- [ ] PMM Boundary Validation
- [x] PMM Out-of-Memory Handling
- [x] PMM Testing (kiểm tra cấp phát và giải phóng cơ bản khi kernel khởi động)
### 2.2 Virtual Memory & Paging
- [x] Page Directory
- [x] Page Table
- [x] PDE / PTE
- [x] Identity Mapping
- [x] Load CR3
- [x] Enable Paging
- [x] Dynamic Page Mapping
- [x] Page Unmapping
- [x] TLB Invalidation
- [x] Page Fault Handler (ghi địa chỉ/lý do lỗi rồi dừng kernel)
- [x] Page Permissions (read-only/writable và supervisor/user)
- [x] Virtual Page Allocator (cấp phát dải trang ảo liên tiếp)
- [ ] User / Kernel Address Space Design
- [ ] Address Space Isolation
### 2.3 Kernel Heap
- [ ] Kernel Heap Initialization
- [x] kmalloc()
- [x] kfree()
- [x] krealloc()
- [x] kcalloc()
- [x] Memory Alignment
- [x] Free List / Allocation Strategy
- [x] Memory Block Coalescing
- [ ] Heap Testing

Heap API được khai báo tại `include/kernel/heap.h` và triển khai tại
`src/kernel/heap.c`. Heap chưa được khởi tạo hoặc kiểm thử trong lúc kernel chạy.
### 2.4 Kernel Support Library
- [x] memcpy()
- [x] memset()
- [x] memcmp()
- [x] strlen()
- [x] strcmp()
- [x] strcpy()
- [x] Integer Formatting
- [x] Kernel Logging
- [x] Kernel Static Library (libk.a)

Giới hạn hiện tại: PMM quản lý tối đa 16 MiB RAM. Paging identity-map 16 MiB đầu;
VM allocator cấp các dải trang liên tiếp trong vùng ảo `0x01000000`–`0x3FFFFFFF`.
Page Fault handler chưa có demand paging; ngoài hai lỗi bảo vệ được tạo có chủ ý
trong bài kiểm tra Ring 3, lỗi trang khác vẫn dừng Kernel. Quyền trang chưa bao
gồm NX. Ring 3 hiện dùng chung page directory với Kernel, chưa có cách ly address
space/process. Kernel heap hiện chưa được khởi tạo với vùng nhớ thực tế; VM
allocator riêng không thay thế kernel heap.

Mục tiêu: Kernel quản lý được RAM, cấp phát bộ nhớ vật lý và ảo, đồng thời cung cấp các tiện ích dùng chung.
## Giai đoạn 3 — Process & Execution Management
Đây là giai đoạn biến Kernel từ một chương trình chạy độc lập thành một hệ điều hành có khả năng chạy nhiều chương trình.
### 3.1 CPU Privilege & Execution
- [x] TSS
- [ ] Kernel Stack per Task
- [x] Ring 3 / User Mode
- [x] Ring 0 / Kernel Mode
- [x] User-to-Kernel Transition
- [x] Kernel-to-User Transition
- [x] Protection Boundary

Mốc này thiết lập GDT phẳng với segment Kernel/User, TSS và kernel stack cho
transition; `iret` đưa chương trình User vào Ring 3. `int 0x80` là cổng syscall
DPL 3 để quay vào Ring 0. Chương trình thử ghi vào User Code chỉ đọc và đọc trang
Kernel; Page Fault handler chỉ phục hồi đúng hai fault thử nghiệm này. Các kết quả
được báo qua syscall. Đây là một chương trình thử nghiệm duy nhất, chưa phải cơ
chế process hay address-space isolation. User Code/Stack đặt tại `0x40000000` và
`0x40400000`, mỗi vùng ở một PDE riêng và ngoài vùng identity-map của Kernel.
### 3.2 Process Management
- [ ] Process Control Block (PCB)
- [ ] Process Creation
- [ ] Process Termination
- [ ] Process State Management
- [ ] Parent / Child Relationship
- [ ] Process ID
- [ ] Process Resource Management
### 3.3 Thread Management
- [ ] Thread Control Block (TCB)
- [ ] Thread Creation
- [ ] Thread Termination
- [ ] Thread Stack
- [ ] Thread State
- [ ] Kernel Thread
- [ ] User Thread
### 3.4 Context Switching & Scheduler
- [ ] CPU Context Save / Restore
- [ ] Context Switching
- [ ] Ready Queue
- [ ] Round Robin Scheduler
- [ ] Timer-based Preemption
- [ ] Sleep / Wakeup
- [ ] Priority Scheduling
- [ ] Synchronization
- [ ] Mutex
- [ ] Semaphore
- [ ] Condition Variable
### 3.5 IPC
- [ ] Pipe
- [ ] Shared Memory
- [ ] Message Queue
- [ ] Signals
- [ ] Inter-Process Synchronization
Mục tiêu: MyOS có thể chạy nhiều process và thread độc lập, phân chia thời gian CPU và cách ly bộ nhớ.
## Giai đoạn 4 — OS ABI & System API
Nền tảng quan trọng nhất cho tính Language-Independent
Đây là lớp giao tiếp giữa mọi chương trình và Kernel.
### 4.1 System Call Interface
- [ ] System Call Entry
- [ ] System Call Dispatcher
- [ ] System Call Number Convention
- [ ] Argument Passing Convention
- [ ] Return Value Convention
- [ ] Error Code Convention
- [ ] User-to-Kernel Validation
- [ ] System Call Documentation
### 4.2 Core System APIs
- [ ] Process API
- [ ] Thread API
- [ ] File API
- [ ] Memory Mapping API
- [ ] Time API
- [ ] Synchronization API
- [ ] IPC API
- [ ] Device I/O API
- [ ] Networking API
### 4.3 ABI Specification
- [ ] CPU Architecture ABI
- [ ] Calling Convention
- [ ] Stack Layout
- [ ] Register Usage
- [ ] Data Type Size / Alignment
- [ ] Struct Layout
- [ ] Symbol Naming
- [ ] System Call ABI
- [ ] Binary Compatibility Policy
- [ ] ABI Versioning
Mục tiêu: Compiler và runtime không cần biết cách Kernel triển khai bên trong. Chúng chỉ cần tuân theo ABI đã công bố.
## Giai đoạn 5 — Storage, Filesystem & I/O
### 5.1 Storage Layer
- [ ] Disk Driver
- [ ] ATA / IDE hoặc AHCI Driver
- [ ] Block Device Interface
- [ ] Disk Read / Write
- [ ] Disk Partition Support
### 5.2 Filesystem
- [ ] Filesystem Driver
- [ ] File Metadata
- [ ] Directory Management
- [ ] File Read / Write
- [ ] File Creation / Deletion
- [ ] Path Resolution
- [ ] File Descriptor
- [ ] File Permissions
### 5.3 Virtual Filesystem (VFS)
- [ ] VFS Architecture
- [ ] Common File Interface
- [ ] Filesystem Mounting
- [ ] Multiple Filesystem Support
- [ ] Device Files
### 5.4 Device & Network I/O
- [ ] Device Abstraction
- [ ] Character Device
- [ ] Block Device
- [ ] Network Driver
- [ ] Socket API
- [ ] TCP/IP Stack
Mục tiêu: Chương trình có thể đọc, ghi file, tương tác với thiết bị và giao tiếp qua mạng.
## Giai đoạn 6 — Executable Format & Language Runtime
Đây là giai đoạn giúp MyOS thực thi chương trình từ nhiều compiler và interpreter khác nhau.
### 6.1 Executable Loader
- [ ] ELF Parser
- [ ] ELF Validation
- [ ] ELF Segment Loading
- [ ] Program Header Parsing
- [ ] Entry Point Initialization
- [ ] User Stack Initialization
- [ ] argc / argv
- [ ] Environment Variables (envp)
- [ ] Relocation Support
- [ ] Dynamic Linking
- [ ] Shared Library Loading
### 6.2 C Runtime
- [ ] Startup Code (crt0)
- [ ] libc
- [ ] Standard I/O
- [ ] Memory Allocation
- [ ] String Library
- [ ] File API
- [ ] Process API
### 6.3 C++ Runtime
- [ ] C++ ABI
- [ ] operator new
- [ ] operator delete
- [ ] Global Constructors
- [ ] Global Destructors
- [ ] Exception Handling
- [ ] RTTI
- [ ] Standard Library (libstdc++ hoặc libc++)
### 6.4 Other Language Runtimes
- [ ] Rust Runtime / Standard Library
- [ ] Go Runtime / Garbage Collector
- [ ] Java Virtual Machine
- [ ] Python Interpreter
- [ ] Lua Interpreter
- [ ] WASM Runtime (WebAssembly)
Mục tiêu: Các ngôn ngữ có thể sử dụng runtime riêng nhưng vẫn truy cập cùng OS API.

Lưu ý: Không phải tất cả ngôn ngữ đều cần ELF native. Ví dụ JVM thực thi Java bytecode, còn WASM runtime thực thi WebAssembly module. Ta có thể bổ sung các loader/runtime này sau.
## Giai đoạn 7 — Compiler & Toolchain
### 7.1 Cross Compilation
- [ ] MyOS Target Triple
- [ ] Cross GCC
- [ ] Cross G++
- [ ] Binutils
- [ ] Assembler
- [ ] Linker
- [ ] Compiler Target Configuration
- [ ] MyOS SDK
- [ ] Standard Headers
- [ ] Static Library Linking
### 7.2 Native Toolchain
- [ ] Port GCC
- [ ] Port G++
- [ ] Port Binutils
- [ ] Port Make
- [ ] Port CMake
- [ ] Compiler Driver Configuration
- [ ] Native Library Linking
### 7.3 Additional Language Toolchains
- [ ] Rust Compiler
- [ ] Go Compiler
- [ ] Java Toolchain
- [ ] Python Development Tools
- [ ] WebAssembly Toolchain
Mục tiêu: Có thể biên dịch chương trình cho MyOS từ Linux trước, sau đó biên dịch trực tiếp trên MyOS.
## Giai đoạn 8 — User Environment & Development Platform
### 8.1 Shell
- [ ] Command Parser
- [ ] Command Execution
- [ ] Environment Variables
- [ ] Path Resolution
- [ ] Command Arguments
- [ ] Pipes / Redirection
### 8.2 User Applications
- [ ] Text Editor
- [ ] File Manager
- [ ] Terminal
- [ ] System Utilities
- [ ] Process Viewer
- [ ] Memory Viewer
### 8.3 Development Environment
- [ ] C/C++ Development SDK
- [ ] Build System
- [ ] Package Manager
- [ ] Debugger
- [ ] Profiling Tools
- [ ] Documentation
- [ ] Language Package Support