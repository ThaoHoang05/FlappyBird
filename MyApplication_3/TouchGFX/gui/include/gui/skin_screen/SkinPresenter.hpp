#ifndef SKINPRESENTER_HPP
#define SKINPRESENTER_HPP

#include <gui/model/ModelListener.hpp>
#include <mvp/Presenter.hpp>

using namespace touchgfx;

class SkinView;

class SkinPresenter : public touchgfx::Presenter, public ModelListener
{
public:
    SkinPresenter(SkinView& v);

    /**
     * The activate function is called automatically when this screen is "switched in"
     * (ie. made active). Initialization logic can be placed here.
     */
    virtual void activate();

    /**
     * The deactivate function is called automatically when this screen is "switched out"
     * (ie. made inactive). Teardown functionality can be placed here.
     */
    virtual void deactivate();

    virtual ~SkinPresenter() {}
    void saveSkin(uint8_t id);

private:
    SkinPresenter();

    SkinView& view;
};

#endif // SKINPRESENTER_HPP
