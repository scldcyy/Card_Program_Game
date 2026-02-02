#pragma once
#include "Card.h"
#include <vector>
#include <memory>

class VirtualMachine {
public:
    // 运行一组卡牌序列
    void RunSequence(BattleContext& ctx, std::vector<std::shared_ptr<Card>>& cards) {
        ctx.Log("--- Compilation Started ---");
        
        try {
            for (auto& card : cards) {
                // 模拟消耗 Mana
                if (ctx.playerMana >= card->cost) {
                    ctx.playerMana -= card->cost;
                    ctx.Log("Executing: " + card->name);
                    card->Execute(ctx);
                } else {
                    ctx.Log("Error: Not enough Mana for " + card->name);
                    break;
                }
            }
        } catch (const std::exception& e) {
            // 捕获运行时错误 (比如空栈弹出的异常)
            ctx.Log("RUNTIME ERROR: " + std::string(e.what()));
            // 这里可以设计扣除玩家血量的惩罚逻辑
        }

        ctx.Log("--- Execution Finished ---");
    }
};