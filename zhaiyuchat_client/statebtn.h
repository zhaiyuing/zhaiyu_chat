#ifndef STATEBTN_H
#define STATEBTN_H

#include <QPushButton>

class StateBtn : public QPushButton
{
    Q_OBJECT
public:
    StateBtn(QWidget * parent = nullptr);
    ~StateBtn();
    void SetState(QString normal, QString hover, QString press);

protected:
    virtual void enterEvent(QEnterEvent *event) override;           //鼠标进入
    virtual void leaveEvent(QEvent *event) override;                //鼠标离开
    virtual void mousePressEvent(QMouseEvent *event) override;      //鼠标点击
    virtual void mouseReleaseEvent(QMouseEvent *event) override;    //鼠标释放

private:
    QString _normal;
    QString _hover;
    QString _press;
};

#endif // STATEBTN_H


































