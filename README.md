# [FPT Software - HUST] IoT - Automotive Intership 2025.1
- Dự án cuối khóa thực tập có đề tài **"Smart Door Lock"** tập trung vào:
    - Phát triển firmware trên Platform EFG32MG12 thông qua eclipse IDE *Simplicity Studio V5* (Sillicon Labs)
    - Sử dụng giao thức truyền thông **Zigbee** trong môi trường mạng LAN/Ethernet để truyền nhận các bản tin 
    - Ứng dụng vào phát triển hệ thống cửa tự động sử dụng cảm biến vân tay ZW111 để khóa mở cửa
    - Theo dõi phần trăm pin thực tế 

# GIT Submodule in this repo 
## 1. Flow chuẩn cho submodule
### Case A -- Repo con chưa có trên (chưa push)
1. Tạo repo con & push lên GitHub 

```bash
cd path/to/child-repo # Di den repo con (chu y phai khac folder voi repo cha)
git init # Khoi tao git 
git add .  # Them toan bo noi dung 
git commit -m "Initial commit" # Commit no 
git remote add origin https://github.com/<user>/<child>.git # Gan link repo tren gitHub
git push -u origin main # Day len tren server 
```
- Lý do phải làm thế với repo con vì để có được submodule từ repo cha, yêu cầu repo con đó phải tồn tại trên gitHub cũng như không phải là repo độc lập.
- Khi đó Repo con đã có sẵn trên GitHub
- Thế nên cần phải push nội dung repo con lên trước rồi từ đó mới git submodule vào repo cha cần làm

2. Trong repo cha: add submodule

```bash
cd path/to/parent-repo # Di den repo cha (ben trong repo cha khong co .git doc lap nao)
git submodule add https://github.com/<user>/<child>.git Zigbee_EndDeviceTest/ZW111_lib # Them repo con da con tren server GitHub clone vao 1 folder
git commit -m "Add submodule ZW111_lib" 
git push
```
### Case B -- Repo con đã có sẵn trên GitHub (đã push từ folder khác)
- Việc này tương tự như bạn muốn biến Repo của người khác thành Repo của mình
1. Trong repo cha: add submodule

```bash 
cd path/to/parent-repo
git submodule add https://github.com/<user-or-org>/<child>.git Zigbee_EndDeviceTest/ZW111_lib
git commit -m "Add submodule ZW111_lib"
git push
```
- Khi dùng Submodule add, tự động git sẽ clone repo đó về máy bạn thành 1 repo lồng bên trong đồng thời tạo ra file `.gitmodules`

2. Nếu muốn clone một repo có Submodule bên trong: 

```bash
git clone --recurse-submodules <parent-url>
# hoac
git submodule update --init --recursive
```
3. Update submodule 
- Do bản thân repo con cũng là 1 repo nên cần phải update nó trước khi push lên từ repo cha 
- Làm việc trong submodule 

```bash
cd Zigbee_EndDeviceTest/ZW111_lib
git switch main
# edit...
git commit -am "Update"
git push
```
- Lúc này repo con sẽ sinh ra 1 commit mới, bạn cần phải checkout lại về nhánh `main` của repo con trước khi push lên từ repo cha bằng lệnh `git checkout` và `git submodule update --init --recursive` de update lại những thay đổi từ repo con
- Lúc này quay về repo cha để push tổng thể lên 

```bash 
cd ../../
git add Zigbee_EndDeviceTest/ZW111_lib
git commit -m "Bump submodule"
git push
```

## Lỡ commit hỏng khiến cho git track các folder/file không mong muốn
- Lúc này, nếu dùng `git rm -r --cached .` thì nó chỉ bỏ track từ commit mới trở đi, không xóa lịch sử
- Nhánh `main` vẫn chứa các commit/objects nặng trước, nếu `git push` lên thì vẫn phải gửi history mà remote chưa có. 

Cách khắc phục: 
### Làm lại từ đầu bằng orphan + force push
- Dùng khi bạn muốn repo remote trở thành mới tinh (xóa lịch sử)

```bash 
git checkout --orphan clean-main   # tạo nhánh mới không history
git rm -r --cached .              # bỏ tracking toàn bộ index cũ
git add .                         # add lại đúng file bạn muốn
git commit -m "Initial clean"     # commit đầu tiên của nhánh mới
git branch -M main                # đổi tên nhánh thành main
git push --force-with-lease origin main
```
> Trước đó nhớ thêm `.gitignore` và xóa build artifacts khỏi thư mục làm việc để tránh repo lại phình.
