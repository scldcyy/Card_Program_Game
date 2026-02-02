#pragma once
#include "BattleContext.h"
#include <memory>
#include <string>

// 卡牌基类
class Card {
public:
    std::string name;
    int cost;

    Card(std::string n, int c) : name(n), cost(c) {}
    virtual ~Card() = default;

    // 纯虚函数：子类必须实现具体的执行逻辑
    virtual void Execute(BattleContext& ctx) = 0;
};

// 1. 变量卡 (Variable Card) - 提供数值
class IntCard : public Card {
    int value;
public:
    IntCard(int v) : Card("Integer " + std::to_string(v), 1), value(v) {}
    
    void Execute(BattleContext& ctx) override {
        ctx.Push(value);
    }
};

// 2. 运算符卡 (Operator Card) - 修改数值
class AddCard : public Card {
public:
    AddCard() : Card("ADD (+)", 1) {}

    void Execute(BattleContext& ctx) override {
        // 从栈中弹出两个数进行相加
        int b = ctx.Pop();
        int a = ctx.Pop();
        int result = a + b;
        ctx.Log("Executing ADD: " + std::to_string(a) + " + " + std::to_string(b) + " = " + std::to_string(result));
        ctx.Push(result);
    }
};

// 3. 输出卡 (Output Card) - 造成伤害
class PrintCard : public Card {
public:
    PrintCard() : Card("PRINT (Attack)", 2) {}

    void Execute(BattleContext& ctx) override {
        int damage = ctx.Pop();
        ctx.enemyHP -= damage;
        ctx.Log(">>> PRINT EXECUTED! Dealt " + std::to_string(damage) + " Damage to Bug!");
        ctx.Log(">>> Enemy HP remaining: " + std::to_string(ctx.enemyHP));
    }
};