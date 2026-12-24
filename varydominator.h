#ifndef VARYDOMINATOR_H
#define VARYDOMINATOR_H

#include "dominator.h"

// 前置第 1 关（1-1）专属 Scary 大人：嘴硬心软新手引导
class Dominator_1_1 : public Dominator
{
    Q_OBJECT
public:
    Dominator_1_1();
protected:
    void waveEvent() override;
    void btnEvent() override;
};

// 前置第 2 关（1-2）专属 Scary 大人：三路扩建 + 向日葵经济教学
class Dominator_1_2 : public Dominator
{
    Q_OBJECT
public:
    Dominator_1_2();
protected:
    void waveEvent() override;
    void btnEvent() override;
};

// 前置第 3 关（1-3）专属 Scary 大人：坚果墙 + 铲子 + 路障僵尸教学
class Dominator_1_3 : public Dominator
{
    Q_OBJECT
public:
    Dominator_1_3();
protected:
    void waveEvent() override;
    void btnEvent() override;
};

// 前置第 4 关（1-4）专属 Scary 大人：5 路全开 + 25 阳光土豆雷省钱过渡教学
class Dominator_1_4 : public Dominator
{
    Q_OBJECT
public:
    Dominator_1_4();
protected:
    void waveEvent() override;
    void btnEvent() override;
};

// 前置第 5 关（1-5）专属 Scary 大人：铁桶僵尸登场 + 樱桃炸弹救场教学
class Dominator_1_5 : public Dominator
{
    Q_OBJECT
public:
    Dominator_1_5();
protected:
    void waveEvent() override;
    void btnEvent() override;
};

// 前置第 6 关（1-6）专属 Scary 大人：寒冰射手减速对抗铁栅门与橄榄球僵尸，考前最终热身
class Dominator_1_6 : public Dominator
{
    Q_OBJECT
public:
    Dominator_1_6();
protected:
    void waveEvent() override;
    void btnEvent() override;
};

// 前置第 7 关（1-7）专属 Scary 大人：大嘴花一口吞高甲僵尸 + 坚果护航教学
class Dominator_1_7 : public Dominator
{
    Q_OBJECT
public:
    Dominator_1_7();
protected:
    void waveEvent() override;
    void btnEvent() override;
};

// 前置第 8 关（1-8）专属 Scary 大人：白天全套 8 植物收官 + 双发射手双倍火力教学
class Dominator_1_8 : public Dominator
{
    Q_OBJECT
public:
    Dominator_1_8();
protected:
    void waveEvent() override;
    void btnEvent() override;
};

// 黑夜第 1 关（2-1）专属 Scary 大人：无天降阳光 + 0 阳光小喷菇免费防线教学
class Dominator_2_1 : public Dominator
{
    Q_OBJECT
public:
    Dominator_2_1();
protected:
    void waveEvent() override;
    void btnEvent() override;
};

// 黑夜第 2 关（2-2）专属 Scary 大人：25 阳光阳光菇成长经济教学 + 催熟互动
class Dominator_2_2 : public Dominator
{
    Q_OBJECT
public:
    Dominator_2_2();
protected:
    void waveEvent() override;
    void btnEvent() override;
};

// 黑夜第 3 关（2-3）专属 Scary 大人：大喷菇穿透铁栅门群攻教学
class Dominator_2_3 : public Dominator
{
    Q_OBJECT
public:
    Dominator_2_3();
protected:
    void waveEvent() override;
    void btnEvent() override;
};

// 黑夜第 4 关（2-4）专属 Scary 大人：胆小菇（Scary 大人原型！）远程狙击主场
class Dominator_2_4 : public Dominator
{
    Q_OBJECT
public:
    Dominator_2_4();
protected:
    void waveEvent() override;
    void btnEvent() override;
};

// 黑夜第 5 关（2-5）专属 Scary 大人：寒冰菇全屏冻结控场教学
class Dominator_2_5 : public Dominator
{
    Q_OBJECT
public:
    Dominator_2_5();
protected:
    void waveEvent() override;
    void btnEvent() override;
};

// 黑夜第 6 关（2-6）专属 Scary 大人：毁灭菇核爆清屏 + 弹坑机制，黑夜章节收官战
class Dominator_2_6 : public Dominator
{
    Q_OBJECT
public:
    Dominator_2_6();
protected:
    void waveEvent() override;
    void btnEvent() override;
};

class Dominator_2 : public Dominator
{
    Q_OBJECT
public:
    Dominator_2();
};
class Dominator_3 : public Dominator
{
    Q_OBJECT
public:
    Dominator_3();
};
#endif // VARYDOMINATOR_H
