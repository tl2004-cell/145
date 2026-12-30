#include <iostream>
#include <limits>
#include <new>
#include <vector>

typedef int DataType;

struct Node {
    DataType data;
    Node* next;
};

bool initList(Node*& head) {
    head = new (std::nothrow) Node;
    if (head == nullptr) {
        return false;
    }
    head->data = 0;
    head->next = nullptr;
    return true;
}

void clearList(Node* head) {
    if (head == nullptr) {
        return;
    }
    Node* current = head->next;
    while (current != nullptr) {
        Node* next = current->next;
        delete current;
        current = next;
    }
    head->next = nullptr;
}

bool createByHeadInsertion(Node* head, const DataType values[], int count) {
    if (head == nullptr || count < 0) {
        return false;
    }
    clearList(head);
    for (int i = 0; i < count; ++i) {
        Node* node = new (std::nothrow) Node;
        if (node == nullptr) {
            clearList(head);
            return false;
        }
        node->data = values[i];
        node->next = head->next;
        head->next = node;
    }
    return true;
}

bool createByTailInsertion(Node* head, const DataType values[], int count) {
    if (head == nullptr || count < 0) {
        return false;
    }
    clearList(head);
    Node* tail = head;
    for (int i = 0; i < count; ++i) {
        Node* node = new (std::nothrow) Node;
        if (node == nullptr) {
            clearList(head);
            return false;
        }
        node->data = values[i];
        node->next = nullptr;
        tail->next = node;
        tail = node;
    }
    return true;
}

bool isEmpty(const Node* head) {
    return head == nullptr || head->next == nullptr;
}

int listLength(const Node* head) {
    int count = 0;
    if (head == nullptr) {
        return count;
    }
    for (const Node* current = head->next; current != nullptr; current = current->next) {
        ++count;
    }
    return count;
}

void displayList(const Node* head) {
    if (isEmpty(head)) {
        std::cout << "链表为空。\n";
        return;
    }
    std::cout << "链表内容：";
    for (const Node* current = head->next; current != nullptr; current = current->next) {
        std::cout << current->data;
        if (current->next != nullptr) {
            std::cout << ' ';
        }
    }
    std::cout << '\n';
}

void destroyList(Node*& head) {
    if (head == nullptr) {
        return;
    }
    clearList(head);
    delete head;
    head = nullptr;
}

bool readInt(const char* prompt, int& value) {
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            return true;
        }
        if (std::cin.eof()) {
            return false;
        }
        std::cout << "输入无效，请输入整数。\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

bool readValues(std::vector<DataType>& values) {
    int count;
    if (!readInt("请输入结点个数：", count)) {
        return false;
    }
    if (count < 0) {
        std::cout << "结点个数不能为负数。\n";
        return false;
    }

    values.clear();
    values.reserve(static_cast<std::size_t>(count));
    for (int i = 0; i < count; ++i) {
        int value;
        if (!readInt("请输入结点数据：", value)) {
            return false;
        }
        values.push_back(value);
    }
    return true;
}

int main() {
    Node* head = nullptr;
    if (!initList(head)) {
        std::cerr << "链表初始化失败。\n";
        return 1;
    }

    while (true) {
        std::cout << "\n===== 单链表操作（带头结点）=====\n"
                  << "1. 头插法建立链表\n"
                  << "2. 尾插法建立链表\n"
                  << "3. 判断链表是否为空\n"
                  << "4. 计算链表长度\n"
                  << "5. 输出链表内容\n"
                  << "0. 退出\n";

        int choice;
        if (!readInt("请选择：", choice) || choice == 0) {
            break;
        }

        switch (choice) {
        case 1:
        case 2: {
            std::vector<DataType> values;
            if (!readValues(values)) {
                std::cout << "读取数据失败。\n";
                break;
            }
            bool success = choice == 1
                ? createByHeadInsertion(head, values.data(), static_cast<int>(values.size()))
                : createByTailInsertion(head, values.data(), static_cast<int>(values.size()));
            std::cout << (success ? "建表成功。\n" : "建表失败：内存分配失败。\n");
            break;
        }
        case 3:
            std::cout << (isEmpty(head) ? "链表为空。\n" : "链表非空。\n");
            break;
        case 4:
            std::cout << "链表长度：" << listLength(head) << '\n';
            break;
        case 5:
            displayList(head);
            break;
        default:
            std::cout << "无效选项。\n";
            break;
        }
    }

    destroyList(head);
    return 0;
}
