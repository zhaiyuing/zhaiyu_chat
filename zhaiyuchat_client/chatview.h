#ifndef CHATVIEW_H
#define CHATVIEW_H

#include <QScrollArea>
#include <QVBoxLayout>
#include <QTimer>

class ChatView : public QWidget
{
    Q_OBJECT
public:
    ChatView(QWidget *parent = nullptr);
    void appendChatItem(QWidget *item);         //尾插
    void prependChatItem(QWidget *item);        //头插
    void insertChatItem(QWidget *item);         //中间插

protected:
    bool eventFilter(QObject *o, QEvent *e) override;
    void paintEvent(QPaintEvent *event) override;

private:
    void initStyleSheet();

    QVBoxLayout *m_pVl;             //垂直布局，用于管理聊天项的顺序
    QScrollArea *m_pScrollArea;     //滚动区域，用于承载聊天内容并实现滚动
    bool isAppended;                //是否正在加载

private slots:
    void onVScrollBarMoved(int min, int max);
};

#endif // CHATVIEW_H


































