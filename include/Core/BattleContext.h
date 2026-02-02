#pragma once
#include <vector>
#include <iostream>
#include <string>

// 模拟战斗中的环境数据
class BattleContext {
public:
    // 数据栈 (Stack-based machine 的核心)
    std::vector<int> executionStack;
    
    // 战斗状态
    int enemyHP = 100;
    int playerMana = 10;
    std::vector<std::string> executionLogs; // 记录运行日志

    // 辅助函数：压栈
    void Push(int val) {
        executionStack.push_back(val);
        Log("Push: " + std::to_string(val));
    }

    // 辅助函数：出栈
    int Pop() {
        if (executionStack.empty()) {
            throw std::runtime_error("Stack Underflow! (运行时错误：堆栈为空)");
        }
        int val = executionStack.back();
        executionStack.pop_back();
        return val;
    }

    void Log(const std::string& msg) {
        executionLogs.push_back(msg);
        std::cout << "[System]: " << msg << std::endl; 
    }
};