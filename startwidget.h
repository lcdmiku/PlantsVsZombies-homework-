#ifndef STARTWIDGET_H
#define STARTWIDGET_H

#include <QWidget>
#include <QPushButton>
#include <QPixmap>

class StartWidget : public QWidget
{
    Q_OBJECT
    QPushButton *start_btn;
    QPixmap normalPix;
    QPixmap hoverPix;

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;

public:
    explicit StartWidget(QWidget *parent = nullptr);

signals:
    void startGame();
};

#endif // STARTWIDGET_H
