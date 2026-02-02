#pragma once
#include "Card.h"
#include <memory>
#include <string>
#include <sstream>
#include <iostream>

// 工厂模式：负责根据指令字符串创建具体的卡牌对象
class CardFactory {
public:
    // 解析指令，例如输入 "PUSH 5" 返回一个 IntCard 指针
    static std::shared_ptr<Card> CreateFromCommand(const std::string& commandLine) {
        std::stringstream ss(commandLine);
        std::string type;
        ss >> type; // 读取第一个单词

        if (type == "PUSH") {
            int val;
            if (ss >> val) {
                return std::make_shared<IntCard>(val);
            } else {
                std::cout << "[Server Error] PUSH command requires a number!" << std::endl;
                return nullptr;
            }
        }
        else if (type == "ADD") {
            return std::make_shared<AddCard>();
        }
        else if (type == "PRINT") {
            return std::make_shared<PrintCard>();
        }
        else {
            std::cout << "[Server Error] Unknown Protocol: " << type << std::endl;
            return nullptr;
        }
    }
};