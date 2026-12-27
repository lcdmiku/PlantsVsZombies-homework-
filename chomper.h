#ifndef CHOMPER_H
#define CHOMPER_H

#include "plant.h"

// 大嘴花：张口吞掉前方 1.5 格内的整只僵尸（无视路障/铁桶/铁门），随后进入咀嚼消化期
class Chomper : public Plant
{
    Q_OBJECT
    enum class State { Idle, Attacking, Digesting };
    State state = State::Idle;
    QTimer *digestTimer = nullptr;
    int digestRemainingMs = 0;

    static constexpr int DIGEST_DURATION_MS = 25000; // 消化时长 25s
    static constexpr qreal BITE_RANGE_X = 130.0;     // 前方约 1.5 格
    // Chomper.gif 为 130x114，本体偏左下方，微调使其稳稳居中在草坪格中央
    static constexpr qreal DRAW_OFFSET_X = 18.0;
    static constexpr qreal DRAW_OFFSET_Y = -12.0;

public:
    explicit Chomper(QGraphicsObject *parent = nullptr);
    ~Chomper() override;

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

protected:
    void plantAction() override;

public slots:
    void GamePause() override;
    void GameContinue() override;
};

#endif // CHOMPER_H
