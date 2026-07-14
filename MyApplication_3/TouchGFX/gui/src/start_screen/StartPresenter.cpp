#include <gui/start_screen/StartView.hpp>
#include <gui/start_screen/StartPresenter.hpp>

StartPresenter::StartPresenter(StartView& v)
    : view(v)
{

}

void StartPresenter::activate()
{
    // Lấy điểm từ model
    uint16_t score = model->getBestScore();

    // Đẩy xuống View để hiển thị
    view.setBestScore(score);
}

void StartPresenter::deactivate()
{

}
