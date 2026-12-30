#include <iostream>
#include <limits>
#include <new>
#include <string>

typedef int DataType;

struct LinkStack {
    DataType data;
    LinkStack* next;
};

void initStack(LinkStack*& top) {
    top = nullptr;
}

bool isEmpty(const LinkStack* top) {
    return top == nullptr;
}

bool push(LinkStack*& top, DataType value) {
    LinkStack* node = new (std::nothrow) LinkStack;
    if (node == nullptr) {
        return false;
    }
    node->data = value;
    node->next = top;
    top = node;
    return true;
}

bool pop(LinkStack*& top, DataType& value) {
    if (isEmpty(top)) {
        return false;
    }
    LinkStack* node = top;
    value = node->data;
    top = node->next;
    delete node;
    return true;
}

bool getTop(const LinkStack* top, DataType& value) {
    if (isEmpty(top)) {
        return false;
    }
    value = top->data;
    return true;
}

void destroyStack(LinkStack*& top) {
    DataType ignored;
    while (pop(top, ignored)) {
    }
}

bool isValidBrackets(const std::string& expression) {
    LinkStack* stack;
    initStack(stack);

    bool matched = true;
    for (char ch : expression) {
        if (ch == '(' || ch == '[' || ch == '{') {
            if (!push(stack, static_cast<DataType>(ch))) {
                matched = false;
                break;
            }
        } else if (ch == ')' || ch == ']' || ch == '}') {
            DataType topValue;
            if (!getTop(stack, topValue) ||
                (ch == ')' && topValue != '(') ||
                (ch == ']' && topValue != '[') ||
                (ch == '}' && topValue != '{')) {
                matched = false;
                break;
            }
            DataType ignored;
            pop(stack, ignored);
        } else {
            matched = false;
            break;
        }
    }

    const bool valid = matched && isEmpty(stack);
    destroyStack(stack);
    return valid;
}

template <typename T>
bool readNumber(const char* prompt, T& value) {
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            return true;
        }
        if (std::cin.eof()) {
            return false;
        }
        std::cout << "输入无效，请输入数字。\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

int main() {
    LinkStack* stack;
    initStack(stack);

    while (true) {
        std::cout << "\n===== 链栈操作与括号匹配 =====\n"
                  << "1. 判断链栈是否为空\n"
                  << "2. 入栈整数\n"
                  << "3. 出栈\n"
                  << "4. 获取栈顶元素\n"
                  << "5. 校验括号字符串\n"
                  << "0. 退出\n";

        int choice;
        if (!readNumber("请选择：", choice) || choice == 0) {
            break;
        }

        DataType value;
        switch (choice) {
        case 1:
            std::cout << (isEmpty(stack) ? "链栈为空。\n" : "链栈非空。\n");
            break;
        case 2:
            if (readNumber("请输入要入栈的整数：", value)) {
                std::cout << (push(stack, value) ? "入栈成功。\n" : "入栈失败：内存分配失败。\n");
            }
            break;
        case 3:
            if (pop(stack, value)) {
                std::cout << "出栈元素：" << value << '\n';
            } else {
                std::cout << "出栈失败：链栈为空。\n";
            }
            break;
        case 4:
            if (getTop(stack, value)) {
                std::cout << "栈顶元素：" << value << '\n';
            } else {
                std::cout << "链栈为空，没有栈顶元素。\n";
            }
            break;
        case 5: {
            std::string expression;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "请输入括号字符串：";
            if (!std::getline(std::cin, expression)) {
                break;
            }
            std::cout << (isValidBrackets(expression) ? "匹配\n" : "不匹配\n");
            break;
        }
        default:
            std::cout << "无效选项。\n";
            break;
        }
    }

    destroyStack(stack);
    return 0;
}
