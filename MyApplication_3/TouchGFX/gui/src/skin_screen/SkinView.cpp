#include <gui/skin_screen/SkinView.hpp>

SkinView::SkinView()
{

}

void SkinView::setupScreen()
{
    SkinViewBase::setupScreen();
}

void SkinView::tearDownScreen()
{
    SkinViewBase::tearDownScreen();
}

void SkinView::saveSkinSelection()
{
    // Kiểm tra Radio Button màu đỏ có đang được chọn không (getSelected)
    // Nếu có, truyền 0 (Đỏ). Nếu không, chắc chắn là đang chọn Đen, truyền 1.
    uint8_t selectedId = skinred.getSelected() ? 0 : 1;

    // Gửi giá trị này cho Presenter để lưu xuống Model
    presenter->saveSkin(selectedId);
}
