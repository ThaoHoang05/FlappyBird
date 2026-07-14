#ifndef MAINVIEW_HPP
#define MAINVIEW_HPP

#include <gui_generated/main_screen/MainViewBase.hpp>
#include <gui/main_screen/MainPresenter.hpp>

#include <touchgfx/containers/Container.hpp>

class MainView : public MainViewBase
{
public:
    MainView();
    virtual ~MainView() {}
    virtual void setupScreen();
    virtual void tearDownScreen();
    virtual void handleTickEvent();
    void startGame();

protected:
    	bool isWaitingToStart;
    	bool isPlaying;
        int birdVelocity;
        int gravity;
        int pipeSpeed;
        int pipeGap;
        int currentScore;
        int frameCount;
        int jumpVelocity;
        int maxFallSpeed;

        // Con trỏ trỏ tới skin đang được chọn để dễ thao tác
        touchgfx::ScalableImage* currentBird;

        // Các container dùng để cắt (clip) các chướng ngại vật tránh toạ độ âm
        touchgfx::Container columnContainer1;
        touchgfx::Container columnContainer2;
        touchgfx::Container columnContainer3;

                void updatePipes();
        bool checkCollision();
        void gameOver();
        void resetGame();
        void updateScoreDisplay();
        void adjustDifficulty();
};

#endif // MAINVIEW_HPP
