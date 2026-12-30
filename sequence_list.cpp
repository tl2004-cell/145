#include <iostream>
#include <limits>
#include <new>
#include <string>

struct SqList {
    int* data;
    int length;
    int capacity;
};

bool ensureCapacity(SqList& list, int required) {
    if (required <= list.capacity) {
        return true;
    }

    int newCapacity = list.capacity > 0 ? list.capacity : 10;
    while (newCapacity < required) {
        newCapacity *= 2;
    }

    int* newData = new (std::nothrow) int[newCapacity];
    if (newData == nullptr) {
        return false;
    }
    for (int i = 0; i < list.length; ++i) {
        newData[i] = list.data[i];
    }
    delete[] list.data;
    list.data = newData;
    list.capacity = newCapacity;
    return true;
}

bool initList(SqList& list) {
    list.data = new (std::nothrow) int[10];
    if (list.data == nullptr) {
        list.length = 0;
        list.capacity = 0;
        return false;
    }
    list.length = 0;
    list.capacity = 10;
    return true;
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

bool createList(SqList& list) {
    int count;
    if (!readInt("请输入顺序表元素个数：", count)) {
        return false;
    }
    if (count < 0) {
        std::cout << "元素个数不能为负数。\n";
        return false;
    }
    if (!ensureCapacity(list, count)) {
        std::cout << "内存分配失败。\n";
        return false;
    }

    list.length = 0;
    for (int i = 0; i < count; ++i) {
        int value;
        if (!readInt("请输入元素值：", value)) {
            return false;
        }
        list.data[list.length++] = value;
    }
    return true;
}

bool isEmpty(const SqList& list) {
    return list.length == 0;
}

int listLength(const SqList& list) {
    return list.length;
}

void displayList(const SqList& list) {
    if (isEmpty(list)) {
        std::cout << "顺序表为空。\n";
        return;
    }
    std::cout << "顺序表内容：";
    for (int i = 0; i < list.length; ++i) {
        std::cout << list.data[i] << (i + 1 == list.length ? '\n' : ' ');
    }
}

bool getElement(const SqList& list, int position, int& value) {
    if (position < 1 || position > list.length) {
        return false;
    }
    value = list.data[position - 1];
    return true;
}

int sequentialSearch(const SqList& list, int value) {
    for (int i = 0; i < list.length; ++i) {
        if (list.data[i] == value) {
            return i + 1;
        }
    }
    return -1;
}

bool isSortedAscending(const SqList& list) {
    for (int i = 1; i < list.length; ++i) {
        if (list.data[i - 1] > list.data[i]) {
            return false;
        }
    }
    return true;
}

int binarySearch(const SqList& list, int value) {
    if (!isSortedAscending(list)) {
        return -2;
    }

    int left = 0;
    int right = list.length - 1;
    while (left <= right) {
        int middle = left + (right - left) / 2;
        if (list.data[middle] == value) {
            return middle + 1;
        }
        if (list.data[middle] < value) {
            left = middle + 1;
        } else {
            right = middle - 1;
        }
    }
    return -1;
}

bool insertBefore(SqList& list, int position, int value) {
    if (position < 1 || position > list.length + 1) {
        return false;
    }
    if (!ensureCapacity(list, list.length + 1)) {
        return false;
    }
    for (int i = list.length; i >= position; --i) {
        list.data[i] = list.data[i - 1];
    }
    list.data[position - 1] = value;
    ++list.length;
    return true;
}

bool deleteAt(SqList& list, int position) {
    if (position < 1 || position > list.length) {
        return false;
    }
    for (int i = position; i < list.length; ++i) {
        list.data[i - 1] = list.data[i];
    }
    --list.length;
    return true;
}

int deleteByValue(SqList& list, int value) {
    int kept = 0;
    int removed = 0;
    for (int i = 0; i < list.length; ++i) {
        if (list.data[i] == value) {
            ++removed;
        } else {
            list.data[kept++] = list.data[i];
        }
    }
    list.length = kept;
    return removed;
}

void destroyList(SqList& list) {
    delete[] list.data;
    list.data = nullptr;
    list.length = 0;
    list.capacity = 0;
}

int main() {
    SqList list{};
    if (!initList(list)) {
        std::cerr << "顺序表初始化失败。\n";
        return 1;
    }

    while (true) {
        std::cout << "\n===== 顺序表操作 =====\n"
                  << "1. 创建顺序表\n"
                  << "2. 判断是否为空\n"
                  << "3. 计算长度\n"
                  << "4. 输出顺序表\n"
                  << "5. 获取指定位置元素\n"
                  << "6. 顺序查找\n"
                  << "7. 二分查找（要求升序）\n"
                  << "8. 在指定位置之前插入\n"
                  << "9. 删除指定位置元素\n"
                  << "10. 删除指定值的所有元素\n"
                  << "0. 退出\n";

        int choice;
        if (!readInt("请选择：", choice)) {
            break;
        }
        if (choice == 0) {
            break;
        }

        int position;
        int value;
        switch (choice) {
        case 1:
            if (!createList(list)) {
                std::cout << "创建顺序表失败。\n";
            }
            break;
        case 2:
            std::cout << (isEmpty(list) ? "顺序表为空。\n" : "顺序表非空。\n");
            break;
        case 3:
            std::cout << "顺序表长度：" << listLength(list) << '\n';
            break;
        case 4:
            displayList(list);
            break;
        case 5:
            if (readInt("请输入位置（从 1 开始）：", position)) {
                if (getElement(list, position, value)) {
                    std::cout << "该位置的元素为：" << value << '\n';
                } else {
                    std::cout << "位置超出有效范围。\n";
                }
            }
            break;
        case 6:
            if (readInt("请输入要查找的值：", value)) {
                position = sequentialSearch(list, value);
                std::cout << (position == -1 ? "未找到该元素。\n"
                                             : "元素位置：" + std::to_string(position) + "\n");
            }
            break;
        case 7:
            if (readInt("请输入要查找的值：", value)) {
                position = binarySearch(list, value);
                if (position == -2) {
                    std::cout << "顺序表不是升序，不能进行二分查找。\n";
                } else if (position == -1) {
                    std::cout << "未找到该元素。\n";
                } else {
                    std::cout << "元素位置：" << position << '\n';
                }
            }
            break;
        case 8:
            if (readInt("请输入插入位置（从 1 开始，可为长度 + 1）：", position) &&
                readInt("请输入要插入的元素值：", value)) {
                std::cout << (insertBefore(list, position, value) ? "插入成功。\n"
                                                                   : "插入失败：位置无效或内存不足。\n");
            }
            break;
        case 9:
            if (readInt("请输入要删除的位置（从 1 开始）：", position)) {
                std::cout << (deleteAt(list, position) ? "删除成功。\n" : "位置超出有效范围。\n");
            }
            break;
        case 10:
            if (readInt("请输入要删除的元素值：", value)) {
                std::cout << "共删除 " << deleteByValue(list, value) << " 个元素。\n";
            }
            break;
        default:
            std::cout << "无效选项。\n";
            break;
        }
    }

    destroyList(list);
    return 0;
}
