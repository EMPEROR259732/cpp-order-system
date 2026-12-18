// 小店訂單管理系統（中型專案）
// 功能：新增訂單、查看全部、搜尋客人、統計營業額、刪除訂單
#include <iostream>
#include <string>
#include <vector>

struct Order {
    std::string customer;
    std::string item;
    int quantity;
    int price; // 單價
};

int orderTotal(const Order& o) {
    return o.quantity * o.price;
}

void showOrders(const std::vector<Order>& orders) {
    if (orders.empty()) {
        std::cout << "目前沒有訂單。\n";
        return;
    }
    for (size_t i = 0; i < orders.size(); i++) {
        const Order& o = orders[i];
        std::cout << i + 1 << ". " << o.customer << " | " << o.item
                  << " x" << o.quantity << " | 小計 NT$" << orderTotal(o) << "\n";
    }
}

int main() {
    std::vector<Order> orders;
    int choice = 0;

    while (true) {
        std::cout << "\n===== 小店訂單管理系統 =====\n";
        std::cout << "1. 新增訂單\n2. 查看全部訂單\n3. 搜尋客人\n4. 統計營業額\n5. 刪除訂單\n0. 離開\n";
        std::cout << "請選擇：";
        if (!(std::cin >> choice)) return 0;
        if (choice == 0) break;

        if (choice == 1) {
            Order o;
            std::cout << "客人名字："; std::cin >> o.customer;
            std::cout << "商品名稱："; std::cin >> o.item;
            std::cout << "數量："; std::cin >> o.quantity;
            std::cout << "單價："; std::cin >> o.price;
            orders.push_back(o);
            std::cout << "已新增，小計 NT$" << orderTotal(o) << "\n";
        } else if (choice == 2) {
            showOrders(orders);
        } else if (choice == 3) {
            std::string name;
            std::cout << "輸入客人名字："; std::cin >> name;
            bool found = false;
            for (const Order& o : orders) {
                if (o.customer == name) {
                    std::cout << o.item << " x" << o.quantity
                              << " | 小計 NT$" << orderTotal(o) << "\n";
                    found = true;
                }
            }
            if (!found) std::cout << "找不到這位客人的訂單。\n";
        } else if (choice == 4) {
            int total = 0;
            for (const Order& o : orders) total += orderTotal(o);
            std::cout << "訂單數：" << orders.size() << " 筆\n";
            std::cout << "總營業額：NT$" << total << "\n";
        } else if (choice == 5) {
            showOrders(orders);
            size_t index;
            std::cout << "要刪除第幾筆："; std::cin >> index;
            if (index >= 1 && index <= orders.size()) {
                orders.erase(orders.begin() + (index - 1));
                std::cout << "已刪除。\n";
            } else {
                std::cout << "編號不正確。\n";
            }
        } else {
            std::cout << "請輸入 0 到 5。\n";
        }
    }
    std::cout << "謝謝使用，再見！\n";
    return 0;
}
