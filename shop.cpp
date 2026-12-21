#include "shop.h"
#include <QTimer>
#include <QCursor>

Shop::Shop(QGraphicsObject *parent)
    : CardsContainer(":/res/GameRes/images/Shop.png", parent), totalValue(500)
{
    sunlightText = new QGraphicsSimpleTextItem(this);
    sunlightText->setFont(QFont("Arial", 12, QFont::Bold));
    sunlightText->setBrush(Qt::black);
    sunlightText->setZValue(2);
    updateSunText();
}

Shop::~Shop() {}

void Shop::updateSunText()
{
    sunlightText->setText(QString::number(totalValue));
    // 阳光框在商店图左侧 (约 x=6..70, y=62..82)，保持文字水平居中
    const QRectF br = sunlightText->boundingRect();
    sunlightText->setPos(38.0 - br.width() / 2.0, 62.0);
    updateCardAffordability();
    update();
}

void Shop::updateCardAffordability()
{
    for (Card *card : std::as_const(cards)) {
        // 选卡阶段所有已选卡片保持高亮，进入战斗后按当前阳光刷新明暗
        card->setAffordable(pickingMode || totalValue >= card->getCost());
    }
}

void Shop::flashInsufficientSun()
{
    sunlightText->setBrush(QColor(210, 20, 20));
    QTimer::singleShot(350, this, [this]() {
        sunlightText->setBrush(Qt::black);
    });
}

void Shop::relayoutCards()
{
    for (int i = 0; i < cards.size(); ++i) {
        cards[i]->setPos(72 + i * 55, 5);
    }
}

void Shop::setPickingMode(bool picking)
{
    pickingMode = picking;
    for (Card *card : std::as_const(cards)) {
        card->setDraggable(!picking);
    }
    updateCardAffordability();
}

bool Shop::sunlightValueShow(int sunlightValue, enum PlantType plantType)
{
    if (totalValue + sunlightValue >= 0) {
        totalValue += sunlightValue;
        updateSunText();

        if (plantType != PlantType::None) {
            auto it = std::find_if(cards.begin(), cards.end(), [=](Card *card) {
                return card->getPlantType() == plantType;
            });
            if (it != cards.end()) {
                (*it)->CoolDown();
            }
        }
        return true;
    }
    flashInsufficientSun();
    return false;
}

bool Shop::sunlightValueShow(int sunlightValue)
{
    if (totalValue + sunlightValue >= 0) {
        totalValue += sunlightValue;
        updateSunText();
        return true;
    }
    flashInsufficientSun();
    return false;
}

void Shop::increaseSunlight(int sunlightValue)
{
    totalValue = std::max(totalValue + sunlightValue, 0);
    updateSunText();
}

void Shop::reduceSunlight(int sunlightValue)
{
    increaseSunlight(-sunlightValue);
}

void Shop::setSun(int val)
{
    totalValue = val;
    updateSunText();
}

void Shop::addCard(QString plantName)
{
    if (cards.size() < 6) {
        Card *newCard = new Card(this, plantName);
        newCard->setZValue(1);
        newCard->setScale(0.54);
        newCard->setDraggable(!pickingMode);
        newCard->setAffordable(pickingMode || totalValue >= newCard->getCost());
        newCard->setCursor(Qt::PointingHandCursor);

        connect(newCard, &Card::cardPress, this, [this](Card *clicked) {
            if (pickingMode) {
                // 选卡阶段：单击已选卡片取消选择并放回选卡面板
                removeCard(clicked);
            } else if (!clicked->isCardAffordable()) {
                flashInsufficientSun();
            }
        });

        cards.push_back(newCard);
        relayoutCards();
    }
}

void Shop::removeCard(Card *card)
{
    const int idx = cards.indexOf(card);
    if (idx < 0) return;
    const QString path = card->getPlantPath();
    cards.removeAt(idx);
    card->deleteLater();
    relayoutCards();
    emit cardRemoved(path);
}
