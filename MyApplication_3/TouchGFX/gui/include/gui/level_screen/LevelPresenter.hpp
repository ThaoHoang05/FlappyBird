#ifndef LEVELPRESENTER_HPP
#define LEVELPRESENTER_HPP

#include <gui/model/ModelListener.hpp>
#include <mvp/Presenter.hpp>

using namespace touchgfx;

class LevelView;

class LevelPresenter : public touchgfx::Presenter, public ModelListener
{
public:
    LevelPresenter(LevelView& v);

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

    virtual ~LevelPresenter() {}
    void saveLevel(uint8_t level);
    uint8_t getGameLevel();

private:
    LevelPresenter();

    LevelView& view;
};

#endif // LEVELPRESENTER_HPP
