#include <iostream>
#include <limits>
#include <new>

typedef int Datatype;

struct SeqQueue {
    int front;
    int rear;
    int maxsize;
    Datatype* elements;
};

struct Node {
    Datatype data;
    Node* next;
};

struct LinkQueue {
    Node* front;
    Node* rear;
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

bool initSeqQueue(SeqQueue& queue, int maxsize) {
    if (maxsize <= 0 || maxsize == std::numeric_limits<int>::max()) {
        return false;
    }
    Datatype* elements = new (std::nothrow) Datatype[maxsize + 1];
    if (elements == nullptr) {
        return false;
    }
    delete[] queue.elements;
    queue.front = 0;
    queue.rear = 0;
    queue.maxsize = maxsize;
    queue.elements = elements;
    return true;
}

bool isSeqQueueEmpty(const SeqQueue& queue) {
    return queue.front == queue.rear;
}

bool isSeqQueueFull(const SeqQueue& queue) {
    return (queue.rear + 1) % (queue.maxsize + 1) == queue.front;
}

bool enqueueSeq(SeqQueue& queue, Datatype value) {
    if (isSeqQueueFull(queue)) {
        return false;
    }
    queue.elements[queue.rear] = value;
    queue.rear = (queue.rear + 1) % (queue.maxsize + 1);
    return true;
}

bool dequeueSeq(SeqQueue& queue, Datatype& value) {
    if (isSeqQueueEmpty(queue)) {
        return false;
    }
    value = queue.elements[queue.front];
    queue.front = (queue.front + 1) % (queue.maxsize + 1);
    return true;
}

bool getSeqQueueFront(const SeqQueue& queue, Datatype& value) {
    if (isSeqQueueEmpty(queue)) {
        return false;
    }
    value = queue.elements[queue.front];
    return true;
}

void destroySeqQueue(SeqQueue& queue) {
    delete[] queue.elements;
    queue.elements = nullptr;
    queue.front = 0;
    queue.rear = 0;
    queue.maxsize = 0;
}

void initLinkQueue(LinkQueue& queue) {
    queue.front = nullptr;
    queue.rear = nullptr;
}

bool isLinkQueueEmpty(const LinkQueue& queue) {
    return queue.front == nullptr;
}

bool enqueueLink(LinkQueue& queue, Datatype value) {
    Node* node = new (std::nothrow) Node;
    if (node == nullptr) {
        return false;
    }
    node->data = value;
    node->next = nullptr;
    if (isLinkQueueEmpty(queue)) {
        queue.front = node;
        queue.rear = node;
    } else {
        queue.rear->next = node;
        queue.rear = node;
    }
    return true;
}

bool dequeueLink(LinkQueue& queue, Datatype& value) {
    if (isLinkQueueEmpty(queue)) {
        return false;
    }
    Node* node = queue.front;
    value = node->data;
    queue.front = node->next;
    if (queue.front == nullptr) {
        queue.rear = nullptr;
    }
    delete node;
    return true;
}

bool getLinkQueueFront(const LinkQueue& queue, Datatype& value) {
    if (isLinkQueueEmpty(queue)) {
        return false;
    }
    value = queue.front->data;
    return true;
}

void destroyLinkQueue(LinkQueue& queue) {
    Datatype ignored;
    while (dequeueLink(queue, ignored)) {
    }
}

int main() {
    SeqQueue seqQueue{};
    LinkQueue linkQueue{};
    initLinkQueue(linkQueue);
    if (!initSeqQueue(seqQueue, 5)) {
        std::cerr << "顺序队列初始化失败。\n";
        return 1;
    }

    while (true) {
        std::cout << "\n===== 队列操作 =====\n"
                  << "1. 初始化/重置顺序队列\n"
                  << "2. 判断顺序队列是否为空\n"
                  << "3. 判断顺序队列是否满\n"
                  << "4. 顺序队列入队\n"
                  << "5. 顺序队列出队\n"
                  << "6. 获取顺序队列队首\n"
                  << "7. 判断链队列是否为空\n"
                  << "8. 链队列入队\n"
                  << "9. 链队列出队\n"
                  << "10. 获取链队列队首\n"
                  << "0. 退出\n";

        int choice;
        if (!readNumber("请选择：", choice) || choice == 0) {
            break;
        }

        Datatype value;
        switch (choice) {
        case 1: {
            int capacity;
            if (readNumber("请输入顺序队列可存放的最大元素数：", capacity)) {
                if (initSeqQueue(seqQueue, capacity)) {
                    std::cout << "顺序队列已初始化，容量为 " << capacity << "。\n";
                } else {
                    std::cout << "初始化失败：容量必须为正数且内存分配需成功。\n";
                }
            }
            break;
        }
        case 2:
            std::cout << (isSeqQueueEmpty(seqQueue) ? "顺序队列为空。\n" : "顺序队列非空。\n");
            break;
        case 3:
            std::cout << (isSeqQueueFull(seqQueue) ? "顺序队列已满。\n" : "顺序队列未满。\n");
            break;
        case 4:
            if (readNumber("请输入入队元素：", value)) {
                std::cout << (enqueueSeq(seqQueue, value) ? "入队成功。\n" : "入队失败：顺序队列已满。\n");
            }
            break;
        case 5:
            if (dequeueSeq(seqQueue, value)) {
                std::cout << "出队元素：" << value << '\n';
            } else {
                std::cout << "出队失败：顺序队列为空。\n";
            }
            break;
        case 6:
            if (getSeqQueueFront(seqQueue, value)) {
                std::cout << "顺序队列队首元素：" << value << '\n';
            } else {
                std::cout << "顺序队列为空，没有队首元素。\n";
            }
            break;
        case 7:
            std::cout << (isLinkQueueEmpty(linkQueue) ? "链队列为空。\n" : "链队列非空。\n");
            break;
        case 8:
            if (readNumber("请输入入队元素：", value)) {
                std::cout << (enqueueLink(linkQueue, value) ? "入队成功。\n" : "入队失败：内存分配失败。\n");
            }
            break;
        case 9:
            if (dequeueLink(linkQueue, value)) {
                std::cout << "出队元素：" << value << '\n';
            } else {
                std::cout << "出队失败：链队列为空。\n";
            }
            break;
        case 10:
            if (getLinkQueueFront(linkQueue, value)) {
                std::cout << "链队列队首元素：" << value << '\n';
            } else {
                std::cout << "链队列为空，没有队首元素。\n";
            }
            break;
        default:
            std::cout << "无效选项。\n";
            break;
        }
    }

    destroySeqQueue(seqQueue);
    destroyLinkQueue(linkQueue);
    return 0;
}
