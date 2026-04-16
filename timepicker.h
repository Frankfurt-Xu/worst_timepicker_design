#ifndef TIMEPICKER_H
#define TIMEPICKER_H

#include <QWidget>
#include <QDialog>
#include <QLabel>
#include <QPushButton>
#include <QKeyEvent>
#include <QVector>
#include <QHBoxLayout>
#include <QRandomGenerator>
#include <QShowEvent>
#include <QMouseEvent>
#include <QFont>
#include <QGraphicsOpacityEffect>
// 解锁后弹出的调整窗口
class AdjustWindow : public QDialog
{
    Q_OBJECT
public:
    explicit AdjustWindow(int unlockType, QWidget *parent = nullptr);
    int getCorrectCount() const { return correctCount; }

protected:
    void keyPressEvent(QKeyEvent *event) override;
    void showEvent(QShowEvent *event) override;
    // 新增：鼠标移动事件声明（对应擦除功能）
    void mouseMoveEvent(QMouseEvent *event) override;

private:
    // 确保函数声明与实现一致
    void generateRandomSeq();
    void updateSeqUI();

    int unlockDim;
    int correctCount = 0;
    int currentStep = 0;

    QVector<Qt::Key> randomSeq;
    QVector<QLabel*> seqLabels;
    // 新增：保存hint标签（用于鼠标事件）
    QLabel *hintLab = nullptr;

    const QString COL_NORMAL = "font-size:24px;";
    const QString COL_RIGHT  = "color:yellow; font-size:24px;";
    const QString COL_WRONG  = "color:red; font-size:24px;";
};

// 主窗口
class TimePicker : public QWidget
{
    Q_OBJECT
public:
    explicit TimePicker(QWidget *parent = nullptr);

protected:
    void keyPressEvent(QKeyEvent *event) override;
    void showEvent(QShowEvent *event) override;
    // 新增：鼠标移动事件声明（对应擦除功能）
    void mouseMoveEvent(QMouseEvent *event) override;

private slots:
    // 确保槽函数声明与实现一致
    void resetAllSequence();
    void showFinalTime();

private:
    // 解锁序列
    QVector<Qt::Key> seqHour, seqMin, seqSec;
    QVector<QLabel*> labelsHour, labelsMin, labelsSec;
    int stepH, stepM, stepS, unlockIndex;

    // 时间数据
    int hourVal, minVal, secVal;
    QLabel *labHour, *labMin, *labSec;
    QPushButton *btnConfirm, *btnQuit;
    QLabel *labResult;

    const QString COL_NORMAL = "color:black;";
    const QString COL_RIGHT  = "color:yellow;";

    // 确保函数声明与实现一致
    void updateTimeUI(); // 更新时间显示
};

#endif // TIMEPICKER_H