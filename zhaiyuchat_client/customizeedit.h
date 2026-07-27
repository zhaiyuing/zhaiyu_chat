#ifndef CUSTOMIZEEDIT_H
#define CUSTOMIZEEDIT_H

#include <QLineEdit>
#include <QDebug>

class CustomizeEdit: public QLineEdit
{
    Q_OBJECT
public:
    CustomizeEdit(QWidget *parent = nullptr);
    void SetMaxLength(int maxLen);

protected:
    void focusOutEvent(QFocusEvent *event) override
    {
        // 执行失去焦点时的处理逻辑
        //qDebug() << "CustomizeEdit focusout";
        // 调用基类的focusOutEvent()方法，保证基类的行为得到执行
        QLineEdit::focusOutEvent(event);
        //发送失去焦点得信号
        emit sig_foucus_out();
    }

private:
    void limitTextLength(QString text) {
        if(_max_len <= 0){
            return;
        }

        QByteArray byteArray = text.toUtf8();
        if(byteArray.size() <= _max_len){
            return;
        }

        // 处理中文字符被截断成非法字符的情况
        // 循环删除末尾字符，直到字节数符合限制
        while (byteArray.size() > _max_len) {
            int pos = byteArray.size() - 1;
            // 中文字符起始字节为 11xxxxxx ，后续字节为 10xxxxxx
            // 向前跳过 UTF-8 的后续字节（10xxxxxx），找到当前字符的起始位置
            while (pos >= 0 && (byteArray[pos] & 0xC0) == 0x80) --pos;
            if (pos < 0) break;                     // 安全保护，理论上不会触发
            byteArray.truncate(pos);                // 删除该字符（从起始位置截断）
        }

        this->setText(QString::fromUtf8(byteArray));
    }

    int _max_len;

signals:
    void sig_foucus_out();
};

#endif // CUSTOMIZEEDIT_H



































