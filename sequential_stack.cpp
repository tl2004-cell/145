#include <iostream>
#include <limits>
#include <new>
#include <string>

typedef int DataType;

struct Stack {
    int top;
    int maxsize;
    DataType* elements;
};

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

bool initStack(Stack& stack, int maxsize) {
    if (maxsize <= 0) {
        return false;
    }
    DataType* elements = new (std::nothrow) DataType[maxsize];
    if (elements == nullptr) {
        return false;
    }
    stack.top = -1;
    stack.maxsize = maxsize;
    stack.elements = elements;
    return true;
}

bool isEmpty(const Stack& stack) {
    return stack.top == -1;
}

bool isFull(const Stack& stack) {
    return stack.top == stack.maxsize - 1;
}

bool push(Stack& stack, DataType value) {
    if (isFull(stack)) {
        return false;
    }
    stack.elements[++stack.top] = value;
    return true;
}

bool pop(Stack& stack, DataType& value) {
    if (isEmpty(stack)) {
        return false;
    }
    value = stack.elements[stack.top--];
    return true;
}

bool getTop(const Stack& stack, DataType& value) {
    if (isEmpty(stack)) {
        return false;
    }
    value = stack.elements[stack.top];
    return true;
}

void destroyStack(Stack& stack) {
    delete[] stack.elements;
    stack.elements = nullptr;
    stack.top = -1;
    stack.maxsize = 0;
}

bool convertDecimal(long long number, int base, std::string& result) {
    if (base < 2 || base > 9) {
        return false;
    }

    Stack remainderStack{};
    const int capacity = static_cast<int>(sizeof(unsigned long long) * 8);
    if (!initStack(remainderStack, capacity)) {
        return false;
    }

    const bool isNegative = number < 0;
    unsigned long long magnitude = static_cast<unsigned long long>(number);
    if (isNegative) {
        magnitude = 0ULL - magnitude;
    }

    do {
        const DataType remainder = static_cast<DataType>(magnitude % static_cast<unsigned int>(base));
        if (!push(remainderStack, remainder)) {
            destroyStack(remainderStack);
            return false;
        }
        magnitude /= static_cast<unsigned int>(base);
    } while (magnitude != 0);

    result.clear();
    if (isNegative) {
        result.push_back('-');
    }
    DataType digit;
    while (pop(remainderStack, digit)) {
        result.push_back(static_cast<char>('0' + digit));
    }
    destroyStack(remainderStack);
    return true;
}

int main() {
    constexpr int stackCapacity = 100;
    Stack stack{};
    if (!initStack(stack, stackCapacity)) {
        std::cerr << "顺序栈初始化失败。\n";
        return 1;
    }

    while (true) {
        std::cout << "\n===== 顺序栈操作 =====\n"
                  << "1. 重新初始化顺序栈（容量 100）\n"
                  << "2. 判断顺序栈是否为空\n"
                  << "3. 判断顺序栈是否满\n"
                  << "4. 入栈\n"
                  << "5. 出栈\n"
                  << "6. 获取栈顶元素\n"
                  << "7. 十进制整数转换为 2 至 9 进制\n"
                  << "0. 退出\n";

        int choice;
        if (!readNumber("请选择：", choice) || choice == 0) {
            break;
        }

        int value;
        switch (choice) {
        case 1:
            destroyStack(stack);
            if (initStack(stack, stackCapacity)) {
                std::cout << "已初始化为空栈。\n";
            } else {
                std::cerr << "顺序栈初始化失败。\n";
                return 1;
            }
            break;
        case 2:
            std::cout << (isEmpty(stack) ? "顺序栈为空。\n" : "顺序栈非空。\n");
            break;
        case 3:
            std::cout << (isFull(stack) ? "顺序栈已满。\n" : "顺序栈未满。\n");
            break;
        case 4:
            if (readNumber("请输入要入栈的整数：", value)) {
                std::cout << (push(stack, value) ? "入栈成功。\n" : "入栈失败：顺序栈已满。\n");
            }
            break;
        case 5:
            if (pop(stack, value)) {
                std::cout << "出栈元素：" << value << '\n';
            } else {
                std::cout << "出栈失败：顺序栈为空。\n";
            }
            break;
        case 6:
            if (getTop(stack, value)) {
                std::cout << "栈顶元素：" << value << '\n';
            } else {
                std::cout << "顺序栈为空，没有栈顶元素。\n";
            }
            break;
        case 7: {
            long long number;
            int base;
            if (readNumber("请输入十进制整数：", number) &&
                readNumber("请输入目标进制（2 至 9）：", base)) {
                std::string result;
                if (convertDecimal(number, base, result)) {
                    std::cout << number << " 的 " << base << " 进制表示为：" << result << '\n';
                } else {
                    std::cout << "进制无效，请输入 2 至 9。\n";
                }
            }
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
