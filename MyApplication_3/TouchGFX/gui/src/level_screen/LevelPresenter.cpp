#include <gui/level_screen/LevelView.hpp>
#include <gui/level_screen/LevelPresenter.hpp>

LevelPresenter::LevelPresenter(LevelView& v)
    : view(v)
{

}

void LevelPresenter::activate()
{

}

void LevelPresenter::deactivate()
{

}

void LevelPresenter::saveLevel(uint8_t level)
{
    model->setGameLevel(level);
}

uint8_t LevelPresenter::getGameLevel()
{
    return model->getGameLevel();
}
