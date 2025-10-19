#include <chrono>
#include <iostream>
#include <memory>
#include <string>
#include <thread>

// Bao gồm header chính của MEGA SDK
#include "megaapi.h"

// Lớp Listener để xử lý các sự kiện từ MEGA API
// Bạn cần kế thừa từ MegaListener và override các phương thức ảo
// để nhận thông báo về các sự kiện khác nhau.
class MyMegaListener : public mega::MegaListener {
    public:
      // Được gọi khi một yêu cầu hoàn tất
      void onRequestFinish(mega::MegaApi *api, mega::MegaRequest *request,
                           mega::MegaError *e) override {
            if (e->getErrorCode() != mega::MegaError::API_OK) {
                  std::cout
                      << "Yeu cau hoan tat voi loi: " << e->getErrorString()
                      << std::endl;
            } else {
                  std::cout << "Yeu cau (" << request->toString()
                            << ") hoan tat thanh cong." << std::endl;
            }

            // Ví dụ: kiểm tra loại yêu cầu để xử lý cụ thể
            if (request->getType() == mega::MegaRequest::TYPE_LOGIN) {
                  if (e->getErrorCode() == mega::MegaError::API_OK) {
                        std::cout << "===> DANG NHAP THANH CONG! <==="
                                  << std::endl;
                        // Sau khi đăng nhập, bạn có thể gọi các hàm khác như
                        // lấy danh sách tệp api->fetchNodes();
                  } else {
                        std::cout << "===> DANG NHAP THAT BAI! <==="
                                  << std::endl;
                  }
            }
      }

      // Các phương thức khác bạn có thể override:
      // void onUsersUpdate(mega::MegaApi* api, mega::MegaUserList* users)
      // override; void onNodesUpdate(mega::MegaApi* api, mega::MegaNodeList*
      // nodes) override; void onTransferStart(mega::MegaApi* api,
      // mega::MegaTransfer* transfer) override; void
      // onTransferFinish(mega::MegaApi* api, mega::MegaTransfer* transfer,
      // mega::MegaError* e) override;
      // ...
};

int main() {
      // 1. Tạo một đối tượng Listener
      auto myListener = std::make_unique<MyMegaListener>();

      // 2. Khởi tạo MegaApi
      // Tham số đầu tiên là App Key (để trống nếu không có)
      // Tham số cuối là User Agent, bạn nên đặt tên cho ứng dụng của mình
      std::unique_ptr<mega::MegaApi> megaApi(
          new mega::MegaApi(nullptr, nullptr, nullptr, "MyMegaClient/1.0"));

      // Đăng ký listener để nhận sự kiện
      megaApi->addListener(myListener.get());

      // 3. Đăng nhập
      // CẢNH BÁO: Không bao giờ hardcode thông tin đăng nhập trong ứng dụng
      // thực tế. Đây chỉ là mục đích minh họa.
      std::string email = "YOUR_MEGA_EMAIL";
      std::string password = "YOUR_MEGA_PASSWORD";

      if (email == "YOUR_MEGA_EMAIL" || password == "YOUR_MEGA_PASSWORD") {
            std::cerr << "Vui long thay doi email va password trong main.cpp"
                      << std::endl;
            return 1;
      }

      std::cout << "Dang thu dang nhap voi tai khoan: " << email << std::endl;
      megaApi->login(email.c_str(), password.c_str());

      // 4. Vòng lặp sự kiện
      // MEGA SDK hoạt động theo cơ chế bất đồng bộ.
      // Bạn cần một vòng lặp để giữ cho chương trình chạy và chờ các sự kiện
      // được xử lý.
      std::cout << "Chuong trinh dang chay... De thoat, ban can dung chuong "
                   "trinh (Ctrl+C)."
                << std::endl;

      while (true) {
            // Hàm wait() sẽ chờ một khoảng thời gian hoặc cho đến khi có sự
            // kiện mới Trong một ứng dụng thực tế, đây sẽ là vòng lặp sự kiện
            // của UI (ví dụ: Qt, Win32)
            megaApi->wait();
      }

      // Đoạn code thoát (sẽ không bao giờ chạy tới với vòng lặp while(true))
      // Trong ứng dụng thực tế, khi người dùng đóng cửa sổ, bạn sẽ gọi logout.
      std::cout << "Dang dang xuat..." << std::endl;
      megaApi->logout();

      return 0;
}
