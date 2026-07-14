#ifndef SKINVIEW_HPP
#define SKINVIEW_HPP

#include <gui_generated/skin_screen/SkinViewBase.hpp>
#include <gui/skin_screen/SkinPresenter.hpp>

class SkinView : public SkinViewBase
{
public:
    SkinView();
    virtual ~SkinView() {}
    virtual void setupScreen();
    virtual void tearDownScreen();
    virtual void saveSkinSelection();
protected:
};

#endif // SKINVIEW_HPP
