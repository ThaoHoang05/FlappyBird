#include <gui/skin_screen/SkinView.hpp>
#include <gui/skin_screen/SkinPresenter.hpp>

SkinPresenter::SkinPresenter(SkinView& v)
    : view(v)
{

}

void SkinPresenter::activate()
{

}

void SkinPresenter::deactivate()
{

}

void SkinPresenter::saveSkin(uint8_t id)
{
    model->setSkinId(id);
}
