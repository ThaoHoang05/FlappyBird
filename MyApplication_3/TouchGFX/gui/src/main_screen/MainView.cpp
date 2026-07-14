#include <gui/main_screen/MainView.hpp>
#include <stdlib.h>
#include <texts/TextKeysAndLanguages.hpp>

// ==== Hằng số bố cục ====
// GROUND_Y phải khớp với ngưỡng va chạm mặt đất trong checkCollision()
static const int GROUND_Y = 250;
// Biên an toàn để ống không dính sát mép trên / mép đất
static const int GAP_MARGIN = 20;

// Đặt vị trí một cặp ống theo quy ước và cắt (clip) bằng Container:
static void placePipePairHelper(touchgfx::Container& colCont,
                                touchgfx::ScalableImage& bottomPipe, touchgfx::Image& topPipe,
                                int x, int gapTopY, int pipeGap)
{
    // Ẩn tạm thời để tránh việc dựng hình bị lỗi khi đang thay đổi vị trí
    colCont.setVisible(false);

    // Cài đặt vị trí cho Container cột (Y luôn là 0, chiều cao luôn là GROUND_Y = 250)
    colCont.setPosition(x, 0, 40, GROUND_Y);

    // Định vị các ảnh tương đối bên trong container
    // Ống trên: Y âm để cắt đi phần trên (Y = gapTopY - 105)
    topPipe.setXY(0, gapTopY - 105);

    // Ống dưới: Y dương (Y = gapTopY + pipeGap), co giãn chiều cao để chạm đất (GROUND_Y - Y)
    int bottomY = gapTopY + pipeGap;
    int bottomHeight = GROUND_Y - bottomY;
    if (bottomHeight > 0)
    {
        bottomPipe.setHeight(bottomHeight);
        bottomPipe.setXY(0, bottomY);
    }
    else
    {
        bottomPipe.setHeight(1);
        bottomPipe.setXY(0, bottomY);
    }
}

// Sinh ngẫu nhiên vị trí gap hợp lệ (đảm bảo cả 2 ống đều nằm trong vùng chơi)
static uint32_t randomSeed = 123456789;

static int randomGapTopY(int pipeGap)
{
    int minGapTop = GAP_MARGIN;
    int maxGapTop = GROUND_Y - pipeGap - GAP_MARGIN;

    // Giới hạn maxGapTop không vượt quá 105 để ống trên luôn chạm trần màn hình (không lộ khe hở phía trên)
    if (maxGapTop > 105)
    {
        maxGapTop = 105;
    }

    if (maxGapTop < minGapTop)
    {
        maxGapTop = minGapTop;
    }

    int range = maxGapTop - minGapTop + 1;
    if (range <= 0)
    {
        range = 1;
    }

    // Bộ sinh số ngẫu nhiên LCG (Linear Congruential Generator) tự chế để tránh gọi rand() của thư viện chuẩn.
    // Thư viện chuẩn rand() trên STM32 có thể gọi malloc/mutex ngầm gây lỗi HardFault khi chạy trên board.
    randomSeed = randomSeed * 1103515245 + 12345;
    uint32_t val = (randomSeed / 65536) % 32768;

    return minGapTop + (val % range);
}

MainView::MainView()
{
    isPlaying = false;
    birdVelocity = 0;
    gravity = 1;
    jumpVelocity = -13;
    maxFallSpeed = 8;
    pipeSpeed = 3;
    pipeGap = 150;
    currentScore = 0;
    frameCount = 0;
    currentBird = &redskin;
}

void MainView::setupScreen()
{
    MainViewBase::setupScreen();

    // Loại bỏ các chướng ngại vật khỏi màn hình chính
    remove(cn1); remove(cn2);
    remove(cn3); remove(cn4);
    remove(cn5); remove(cn6);

    // Loại bỏ nút và điểm số tạm thời để căn lại Z-order lên trước các cột
    remove(score);
    remove(returnStart);
    remove(replay);

    // Thêm chướng ngại vật vào container tương ứng
    columnContainer1.add(cn2);
    columnContainer1.add(cn1);
    columnContainer2.add(cn4);
    columnContainer2.add(cn3);
    columnContainer3.add(cn6);
    columnContainer3.add(cn5);

    // Thêm các container vào màn hình chính
    add(columnContainer1);
    add(columnContainer2);
    add(columnContainer3);

    // Thêm lại nút và điểm số để chúng nằm ở trên cùng (Z-order trước nhất)
    add(score);
    add(returnStart);
    add(replay);

    uint8_t skinId = presenter->getSkinId();

    if (skinId == 0) {
        redskin.setVisible(true);
        blackskin.setVisible(false);
        currentBird = &redskin;
    } else {
        redskin.setVisible(false);
        blackskin.setVisible(true);
        currentBird = &blackskin;
    }

    redskin.invalidate();
    blackskin.invalidate();

    uint8_t level = presenter->getGameLevel();

    // Thiết lập TỐC ĐỘ, KHOẢNG CÁCH, TRỌNG LỰC và LỰC NẢY theo độ khó
    // Đã căn chỉnh lại cân bằng vật lý (cảm giác bay nhảy mượt mà hơn, độ rộng khe hở hợp lý)
    if (level == 0) { // Chế độ Python (Dễ nhất)
        pipeSpeed = 1;      // Tốc độ trôi cực kỳ chậm (cố định)
        pipeGap = 140;      // Nới khoảng cách khe hở lên 160px siêu rộng (gấp 5 lần chim)
        gravity = 1;
        jumpVelocity = -12; // Cú nhảy cao -12 theo đúng yêu cầu (cao 78px)
        maxFallSpeed = 4;   // Giới hạn rơi cực kỳ chậm giúp người chơi có nhiều thời gian phản xạ
    }
    else if (level == 1) { // Normal (Trung bình)
        pipeSpeed = 2;      // Tốc độ trôi vừa phải
        pipeGap = 95;       // Khe hở tiêu chuẩn
        gravity = 1;
        jumpVelocity = -10;  // Lực nhảy tiêu chuẩn (cao 36px)
        maxFallSpeed = 6;
    }
    else if (level == 2) { // Huster (Khó nhất)
        pipeSpeed = 3;      // Tốc độ trôi nhanh
        pipeGap = 75;       // Khe hẹp 75px thách thức hơn
        gravity = 2;        // Rơi nhanh gấp đôi
        jumpVelocity = -12; // Nhảy nhạy, giật cục nhanh (cao 42px dưới gravity 2)
        maxFallSpeed = 9;
    }
    // Hiển thị chế độ chơi đã chọn lên TextArea modeText
    if (level == 0)
    {
        modeText.setTypedText(touchgfx::TypedText(T___SINGLEUSE_EVWQ));
    }
    else if (level == 1)
    {
        modeText.setTypedText(touchgfx::TypedText(T___SINGLEUSE_RQ6W));
    }
    else if (level == 2)
    {
        modeText.setTypedText(touchgfx::TypedText(T___SINGLEUSE_3IYE));
    }
    modeText.invalidate(); // Vẽ lại để cập nhật lên màn hình

    resetGame();
}

void MainView::tearDownScreen()
{
    MainViewBase::tearDownScreen();
}

void MainView::resetGame()
{
    isWaitingToStart = true;
    isPlaying = false;
    currentScore = 0;
    adjustDifficulty();
    updateScoreDisplay();
    birdVelocity = 0;
    frameCount = 0;
    int startGap = 160;

    replay.setVisible(false);
    returnStart.setVisible(false);
    replay.invalidate();
    returnStart.invalidate();

    currentBird->setY(100);
    currentBird->invalidate();

    // 3 cột ống khởi tạo, mỗi cột có một gapTopY khác nhau để tạo cảm giác tự nhiên
    // cn1/cn3/cn5 = ống dưới, cn2/cn4/cn6 = ống trên (quy ước thống nhất với updatePipes)
    placePipePairHelper(columnContainer1, cn1, cn2, 320, 70, pipeGap);
    placePipePairHelper(columnContainer2, cn3, cn4, 320 + startGap, 50, pipeGap);
    placePipePairHelper(columnContainer3, cn5, cn6, 320 + startGap * 2, 90, pipeGap);

    // Ống khởi tạo ở ngoài màn hình (X >= 320), đặt ẩn ngay các container để tránh lỗi vẽ ngoài màn hình
    columnContainer1.setVisible(false);
    columnContainer2.setVisible(false);
    columnContainer3.setVisible(false);
}

void MainView::handleTickEvent()
{
    if (isWaitingToStart) return;
    if (!isPlaying) return;

    frameCount++;

    currentBird->invalidate();

    birdVelocity += gravity;
    // Giới hạn tốc độ rơi tối đa để người chơi luôn kịp phản ứng
    if (birdVelocity > maxFallSpeed)
    {
        birdVelocity = maxFallSpeed;
    }
    currentBird->setY(currentBird->getY() + birdVelocity);

    currentBird->invalidate();

    updatePipes();

    if (checkCollision()) {
        gameOver();
    }
}

void MainView::updatePipes()
{
    // Invalidate trước khi di chuyển (chỉ cho các container đang hiển thị)
    if (columnContainer1.isVisible()) columnContainer1.invalidate();
    if (columnContainer2.isVisible()) columnContainer2.invalidate();
    if (columnContainer3.isVisible()) columnContainer3.invalidate();

    // Di chuyển các container sang bên trái
    columnContainer1.setX(columnContainer1.getX() - pipeSpeed);
    columnContainer2.setX(columnContainer2.getX() - pipeSpeed);
    columnContainer3.setX(columnContainer3.getX() - pipeSpeed);

    // Cộng điểm ngay khi bird VỪA vượt qua một cặp ống (không chờ ống recycle off-screen).
    // Vì pipeSpeed có thể > 1px/frame, ta kiểm tra xem mép phải của container có "băng qua"
    // vị trí X của bird trong đúng frame này hay không (cửa sổ rộng = pipeSpeed).
    int birdX = currentBird->getX();
    
    // Cột 1
    int rightEdge1 = columnContainer1.getX() + columnContainer1.getWidth();
    if (rightEdge1 < birdX && rightEdge1 >= birdX - pipeSpeed) {
        currentScore++;
        updateScoreDisplay();
        adjustDifficulty();
        presenter->onScoreIncremented();
    }
    // Cột 2
    int rightEdge2 = columnContainer2.getX() + columnContainer2.getWidth();
    if (rightEdge2 < birdX && rightEdge2 >= birdX - pipeSpeed) {
        currentScore++;
        updateScoreDisplay();
        adjustDifficulty();
        presenter->onScoreIncremented();
    }
    // Cột 3
    int rightEdge3 = columnContainer3.getX() + columnContainer3.getWidth();
    if (rightEdge3 < birdX && rightEdge3 >= birdX - pipeSpeed) {
        currentScore++;
        updateScoreDisplay();
        adjustDifficulty();
        presenter->onScoreIncremented();
    }

    // Tái chế ống bằng cách kiểm tra toạ độ container cột đi quá mép trái màn hình
    if (columnContainer1.getX() < -columnContainer1.getWidth()) {
        int gapTopY = randomGapTopY(pipeGap);
        placePipePairHelper(columnContainer1, cn1, cn2, 320, gapTopY, pipeGap);
    }
    if (columnContainer2.getX() < -columnContainer2.getWidth()) {
        int gapTopY = randomGapTopY(pipeGap);
        placePipePairHelper(columnContainer2, cn3, cn4, 320, gapTopY, pipeGap);
    }
    if (columnContainer3.getX() < -columnContainer3.getWidth()) {
        int gapTopY = randomGapTopY(pipeGap);
        placePipePairHelper(columnContainer3, cn5, cn6, 320, gapTopY, pipeGap);
    }

    // Cập nhật trạng thái hiển thị và invalidate các vùng container thực sự xuất hiện trên màn hình
    // Cột 1
    {
        int x = columnContainer1.getX();
        bool onScreen = (x + 40 > 0 && x < 240);
        columnContainer1.setVisible(onScreen);
        if (onScreen) columnContainer1.invalidate();
    }
    // Cột 2
    {
        int x = columnContainer2.getX();
        bool onScreen = (x + 40 > 0 && x < 240);
        columnContainer2.setVisible(onScreen);
        if (onScreen) columnContainer2.invalidate();
    }
    // Cột 3
    {
        int x = columnContainer3.getX();
        bool onScreen = (x + 40 > 0 && x < 240);
        columnContainer3.setVisible(onScreen);
        if (onScreen) columnContainer3.invalidate();
    }
}

bool MainView::checkCollision()
{
    int bX = currentBird->getX();
    int bY = currentBird->getY();
    int bW = currentBird->getWidth();
    int bH = currentBird->getHeight();

    if (bY + bH >= GROUND_Y) return true;
    if (bY <= 0) return true;

    #define COLLIDE(x1, y1, w1, h1, x2, y2, w2, h2) \
        (x1 < x2 + w2 && x1 + w1 > x2 && y1 < y2 + h2 && y1 + h1 > y2)

    // Cột 1
    if (columnContainer1.isVisible()) {
        int cx = columnContainer1.getX();
        // Ống trên: từ Y = 0 đến Y = cn2.getY() + 105 (chính là gapTopY)
        int topHeight = cn2.getY() + 105;
        if (COLLIDE(bX, bY, bW, bH, cx, 0, 40, topHeight)) return true;
        // Ống dưới: từ Y = cn1.getY() đến GROUND_Y
        int bottomY = cn1.getY();
        int bottomHeight = GROUND_Y - bottomY;
        if (COLLIDE(bX, bY, bW, bH, cx, bottomY, 40, bottomHeight)) return true;
    }
    // Cột 2
    if (columnContainer2.isVisible()) {
        int cx = columnContainer2.getX();
        int topHeight = cn4.getY() + 105;
        if (COLLIDE(bX, bY, bW, bH, cx, 0, 40, topHeight)) return true;
        int bottomY = cn3.getY();
        int bottomHeight = GROUND_Y - bottomY;
        if (COLLIDE(bX, bY, bW, bH, cx, bottomY, 40, bottomHeight)) return true;
    }
    // Cột 3
    if (columnContainer3.isVisible()) {
        int cx = columnContainer3.getX();
        int topHeight = cn6.getY() + 105;
        if (COLLIDE(bX, bY, bW, bH, cx, 0, 40, topHeight)) return true;
        int bottomY = cn5.getY();
        int bottomHeight = GROUND_Y - bottomY;
        if (COLLIDE(bX, bY, bW, bH, cx, bottomY, 40, bottomHeight)) return true;
    }

    return false;
}

void MainView::gameOver()
{
    isPlaying = false;
    presenter->saveScore(currentScore);

    replay.setVisible(true);
    returnStart.setVisible(true);
    replay.invalidate();
    returnStart.invalidate();
}

void MainView::startGame()
{
    if (isWaitingToStart)
    {
        isWaitingToStart = false;
        isPlaying = true;
        birdVelocity = jumpVelocity; // Nảy theo cấp độ Level
    }
    else if (isPlaying)
    {
        birdVelocity = jumpVelocity;
    }
}

void MainView::updateScoreDisplay()
{
    Unicode::snprintf(scoreBuffer, SCORE_SIZE, "%d", currentScore);
    score.invalidate();
}

void MainView::adjustDifficulty()
{
    uint8_t level = presenter->getGameLevel();

    if (level == 0) { // Easy (Python)
        // Giữ tốc độ cố định là 1, không tăng tốc
        pipeSpeed = 1;

        // Cứ mỗi 5 điểm giảm gap đi 2px (tối thiểu 130px) để đảm bảo luôn cực kỳ rộng
        pipeGap = 160 - (currentScore / 5) * 2;
        if (pipeGap < 130) pipeGap = 130;
    }
    else if (level == 1) { // Normal
        // Cứ mỗi 5 điểm tăng speed lên 1 (tối đa 4)
        pipeSpeed = 2 + (currentScore / 5);
        if (pipeSpeed > 4) pipeSpeed = 4;

        // Cứ mỗi 3 điểm giảm gap đi 3px (tối thiểu 70px)
        pipeGap = 95 - (currentScore / 3) * 3;
        if (pipeGap < 70) pipeGap = 70;
    }
    else if (level == 2) { // Huster
        // Cứ mỗi 4 điểm tăng speed lên 1 (tối đa 5)
        pipeSpeed = 3 + (currentScore / 4);
        if (pipeSpeed > 5) pipeSpeed = 5;

        // Cứ mỗi 2 điểm giảm gap đi 3px (tối thiểu 55px)
        pipeGap = 75 - (currentScore / 2) * 3;
        if (pipeGap < 55) pipeGap = 55;
    }
}
