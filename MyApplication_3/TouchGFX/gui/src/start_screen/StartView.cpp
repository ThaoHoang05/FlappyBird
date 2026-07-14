#include <gui/start_screen/StartView.hpp>

StartView::StartView()
{

}

void StartView::setupScreen()
{
    StartViewBase::setupScreen();
}

void StartView::tearDownScreen()
{
    StartViewBase::tearDownScreen();
}

void StartView::setBestScore(uint16_t score)
{
    // bestScoreBuffer là mảng tự động sinh ra bởi TouchGFX khi bạn bật Wildcard buffer
    Unicode::snprintf(bestScoreBuffer, BESTSCORE_SIZE, "%d", score);

    // Yêu cầu vẽ lại text
    bestScore.invalidate();
}
