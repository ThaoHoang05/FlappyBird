#include <gui/level_screen/LevelView.hpp>

LevelView::LevelView()
{

}

void LevelView::setupScreen()
{
    LevelViewBase::setupScreen();

    // Đồng bộ lại trạng thái nút đã chọn từ Model
    uint8_t savedLevel = presenter->getGameLevel();
    if (savedLevel == 0) {
        easy.setSelected(true);
    } else if (savedLevel == 1) {
        normal.setSelected(true);
    } else if (savedLevel == 2) {
        hard.setSelected(true);
    }
}

void LevelView::tearDownScreen()
{
    LevelViewBase::tearDownScreen();
}

void LevelView::saveLevel()
{
    uint8_t selectedLevel = 1; // Mặc định là Normal

    if (easy.getSelected()) {
        selectedLevel = 0; // Python
    }
    else if(normal.getSelected()){
    	selectedLevel = 1; // Normal
    }
    else if (hard.getSelected()) {
        selectedLevel = 2; // Huster
    }

    // Gửi xuống Presenter
    presenter->saveLevel(selectedLevel);
}
