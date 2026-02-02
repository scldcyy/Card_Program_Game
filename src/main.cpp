#include "../include/Core/BattleContext.h"
#include "../include/Core/Card.h"
#include "../include/Core/VirtualMachine.h"
#include "../include/Core/CardFactory.h" // 引入工厂
#include <vector>
#include <memory>
#include <string>
#include <iostream>

int main() {
    // 1. 初始化服务器环境
    BattleContext context;
    VirtualMachine vm;
    std::vector<std::shared_ptr<Card>> serverBuffer; // 服务器接收缓冲区

    std::cout << "=== Codebound Server (Simulated Mode) ===" << std::endl;
    std::cout << "Waiting for client commands..." << std::endl;
    std::cout << "Supported protocols: PUSH <n>, ADD, PRINT, EXECUTE, EXIT" << std::endl;

    // 2. 模拟网络接收循环 (Reactor Loop 的雏形)
    std::string inputLine;
    while (true) {
        std::cout << "\nClient > ";

        // 获取一行输入 (模拟 recv 从 socket 收到数据)
        if (!std::getline(std::cin, inputLine) || inputLine == "EXIT") {
            break;
        }

        // 特殊指令：立即执行当前堆栈
        if (inputLine == "EXECUTE") {
            std::cout << "[Server] Executing Logic Stack..." << std::endl;
            vm.RunSequence(context, serverBuffer);
            serverBuffer.clear(); // 清空缓冲区，等待下一回合
            continue;
        }

        // 3. 使用工厂解析协议
        std::shared_ptr<Card> newCard = CardFactory::CreateFromCommand(inputLine);

        if (newCard != nullptr) {
            serverBuffer.push_back(newCard);
            std::cout << "[Server] ACK: Card '" << newCard->name << "' added to buffer." << std::endl;
        }
    }

    std::cout << "Server shutting down." << std::endl;
    return 0;
}