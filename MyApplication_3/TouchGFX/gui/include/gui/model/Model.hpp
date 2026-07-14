#ifndef MODEL_HPP
#define MODEL_HPP

#pragma once
#include <cstdint>
#include <gui/model/ModelListener.hpp>

class Model
{
public:
    Model();
    void tick();
    void bind(ModelListener* listener)
        {
            modelListener = listener;
        }

    // --- THÊM CÁC HÀM NÀY VÀO ĐÂY ---
    uint16_t getBestScore() const { return bestScore; }
    void saveBestScore(uint16_t score) {
        if (score > bestScore) { bestScore = score; }
    }

    void setSkinId(uint8_t id) { currentSkinId = id; }
    uint8_t getSkinId() const { return currentSkinId; }

    void setGameLevel(uint8_t level) { currentLevel = level; }
    uint8_t getGameLevel() const { return currentLevel; }

    void playScoreEffect();
    void playGameOverEffect();

protected:
    ModelListener* modelListener;
    uint16_t bestScore;
    uint8_t currentSkinId;
    uint8_t currentLevel;
    bool prevButtonState;
    int scoreEffectTicks;
};

#endif // MODEL_HPP
