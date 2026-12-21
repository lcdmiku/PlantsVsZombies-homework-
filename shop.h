#ifndef SHOP_H
#define SHOP_H

#include<QGraphicsSimpleTextItem>
#include"cardscontainer.h"

class Shop : public CardsContainer
{
    Q_OBJECT
    int totalValue;
    QGraphicsSimpleTextItem *sunlightText;
    bool pickingMode = true;//选卡阶段点击已选卡片可取消选择
    void updateSunText();
    void updateCardAffordability();
    void relayoutCards();
    void flashInsufficientSun();
public:
    explicit Shop(QGraphicsObject *parent = nullptr);

    ~Shop() override;

    //显示阳光值并判断阳光是否足够,重载两份
    bool sunlightValueShow(int sunlightValue,enum PlantType plantType =  PlantType::None);
    bool sunlightValueShow(int sunlightValue);
    //减少阳光值或增加阳光值
    void increaseSunlight(int num);
    void reduceSunlight(int num);
    // 设置阳光值
    void setSun(int val);
    //添加卡片
    void addCard(QString plantName);
    //移除单张已选卡片（选卡阶段）
    void removeCard(Card *card);
    //切换选卡阶段 / 战斗阶段
    void setPickingMode(bool picking);
    //得到卡片
    QVector<Card*>& getCards(){return cards;}


signals:
    void cardRemoved(const QString &plantPath);//通知选卡面板恢复该卡片

};

#endif // SHOP_H
