#include <gui/model/Model.hpp>
#include <gui/model/ModelListener.hpp>
#include "main.h"

Model::Model() : modelListener(0), bestScore(0), currentSkinId(0), currentLevel(1), prevButtonState(false), scoreEffectTicks(0) // 0 là mặc định chim đỏ, level 1 (normal)
{
}

void Model::tick()
{
    // Đọc trạng thái nút nhấn ngoài (Ví dụ cắm vào chân PC13)
    // Nếu bạn cắm chân khác, hãy thay GPIOC và GPIO_PIN_13 bằng Port/Pin tương ứng của bạn
	bool currentButtonState = (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0) == GPIO_PIN_SET);

    // CHỈ phát tín hiệu nhảy khi nút VỪA ĐƯỢC NHẤN XUỐNG (sự kiện sườn xuống)
    if (currentButtonState && !prevButtonState)
    {
        if (modelListener)
        {
            modelListener->onUserButtonClicked();
        }
    }

    // Cập nhật trạng thái cho khung hình tiếp theo
    prevButtonState = currentButtonState;

    // Xử lý đếm ngược tắt còi và đèn cho hiệu ứng ghi điểm (không gây đứng màn hình khi đang chơi)
    if (scoreEffectTicks > 0)
    {
        scoreEffectTicks--;
        if (scoreEffectTicks == 0)
        {
            // Thay GPIOG và GPIO_PIN_13 bằng Port và Pin nối đèn + chuông của bạn (Mặc định dùng PG13 - Led xanh có sẵn)
            HAL_GPIO_WritePin(GPIOG, GPIO_PIN_13, GPIO_PIN_RESET);
        }
    }
}

void Model::playScoreEffect()
{
    scoreEffectTicks = 6; // ~100ms ở tần số quét 60Hz
    // Bật đèn và còi kêu (Thay GPIOG, GPIO_PIN_13 bằng Port/Pin của bạn)
    HAL_GPIO_WritePin(GPIOG, GPIO_PIN_13, GPIO_PIN_SET);
}

void Model::playGameOverEffect()
{
    // Tắt các hiệu ứng ghi điểm cũ nếu đang chạy dở
    scoreEffectTicks = 0;

    // Khi thua: Đèn nhấp nháy 3 lần và còi chuông kêu 3 lần (Mỗi lần bật 200ms, tắt 200ms)
    // Vì lúc này game đã dừng nên việc dùng HAL_Delay gây dừng màn hình 1.2s là hoàn toàn chấp nhận được
    for (int i = 0; i < 3; i++)
    {
        HAL_GPIO_WritePin(GPIOG, GPIO_PIN_13, GPIO_PIN_SET);
        HAL_Delay(200);
        HAL_GPIO_WritePin(GPIOG, GPIO_PIN_13, GPIO_PIN_RESET);
        HAL_Delay(200);
    }
}

