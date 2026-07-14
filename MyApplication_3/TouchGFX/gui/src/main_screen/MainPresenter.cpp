#include <gui/main_screen/MainView.hpp>
#include <gui/main_screen/MainPresenter.hpp>

MainPresenter::MainPresenter(MainView& v)
    : view(v)
{

}

void MainPresenter::activate()
{

}

void MainPresenter::deactivate()
{

}

void MainPresenter::onGameOver(uint16_t currentScore)
{
    model->saveBestScore(currentScore);
}

// --- THÊM XUỐNG CUỐI FILE ---
uint8_t MainPresenter::getSkinId()
{
    return model->getSkinId();
}

uint8_t MainPresenter::getGameLevel()
{
    return model->getGameLevel();
}

void MainPresenter::saveScore(uint16_t score)
{
    model->saveBestScore(score);
    model->playGameOverEffect(); // Phát hiệu ứng đèn nháy/chuông kêu 3 lần khi game over
}

void MainPresenter::onScoreIncremented()
{
    model->playScoreEffect(); // Phát hiệu ứng đèn nháy/chuông kêu khi ghi điểm
}

void MainPresenter::onUserButtonClicked()
{
    view.startGame(); // Kích hoạt chạy game ở màn hình chính
}
