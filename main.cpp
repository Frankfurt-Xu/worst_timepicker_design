#include "timepicker.h"
#include <QApplication>
#include <QVBoxLayout>
#include <QFont>
#include <algorithm>

// ===================== 调整窗口实现 =====================
AdjustWindow::AdjustWindow(int unlockType, QWidget *parent)
    : QDialog(parent), unlockDim(unlockType)
{
    setFixedSize(600, 200);
    // 序列布局
    QHBoxLayout *seqLayout = new QHBoxLayout;
    seqLayout->setSpacing(15);
    seqLayout->setAlignment(Qt::AlignCenter);
    for(int i=0;i<10;i++){
        QLabel *lab = new QLabel(this);
        lab->setStyleSheet(COL_NORMAL);
        lab->setAlignment(Qt::AlignCenter);
        seqLabels.append(lab);
        seqLayout->addWidget(lab);
    }
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    QLabel *hint = new QLabel(this);
    switch (unlockType) {
        case 0:
            hint->setText("调整小时");
            break;
        case 1:
            hint->setText("调整分钟");
            break;
        case 2:
            hint->setText("调整秒");
            break;
    }
    mainLayout->addWidget(hint);
    hint->setAlignment(Qt::AlignCenter);
    hint->setFont(QFont("Arial", 20, QFont::Bold));
    mainLayout->addLayout(seqLayout);
    mainLayout->setContentsMargins(30,30,30,30);
    generateRandomSeq();
    updateSeqUI();
}

void AdjustWindow::generateRandomSeq() {
    randomSeq.clear();
    QVector<Qt::Key> keys = {Qt::Key_Up, Qt::Key_Down, Qt::Key_Left, Qt::Key_Right};
    for(int i=0;i<10;i++){
        randomSeq.append(keys[QRandomGenerator::global()->bounded(4)]);
    }
    currentStep = 0;
}

void AdjustWindow::updateSeqUI() {
    for(int i=0;i<10;i++){
        switch(randomSeq[i]){
        case Qt::Key_Up: seqLabels[i]->setText("↑"); break;
        case Qt::Key_Down: seqLabels[i]->setText("↓"); break;
        case Qt::Key_Left: seqLabels[i]->setText("←"); break;
        case Qt::Key_Right: seqLabels[i]->setText("→"); break;
        }
        seqLabels[i]->setStyleSheet(COL_NORMAL);
    }
}

void AdjustWindow::keyPressEvent(QKeyEvent *event) {
    Qt::Key key = (Qt::Key)event->key();
    if(key != Qt::Key_Up && key != Qt::Key_Down && key != Qt::Key_Left && key != Qt::Key_Right)
        return;

    if(key == randomSeq[currentStep]){
        seqLabels[currentStep]->setStyleSheet(COL_RIGHT);
        correctCount++;
    }else{
        seqLabels[currentStep]->setStyleSheet(COL_WRONG);
    }

    currentStep++;
    if(currentStep >= 10){
        generateRandomSeq();
        updateSeqUI();
    }

    this->setFocus();
}

void AdjustWindow::showEvent(QShowEvent *event) {
    this->setFocus();
    QDialog::showEvent(event);
}

// ===================== 主窗口实现 =====================
TimePicker::TimePicker(QWidget *parent)
    : QWidget(parent), stepH(0), stepM(0), stepS(0), unlockIndex(-1),
      hourVal(0), minVal(0), secVal(0)
{
    setWindowTitle("时间选择器");
    setFixedSize(600, 500);
    QFont timeFont("Arial", 28);

    // 固定解锁序列
    seqHour = {Qt::Key_Up, Qt::Key_Right, Qt::Key_Down, Qt::Key_Left, Qt::Key_Up};
    seqMin  = {Qt::Key_Left, Qt::Key_Up, Qt::Key_Right, Qt::Key_Down, Qt::Key_Left, Qt::Key_Right};
    seqSec  = {Qt::Key_Down, Qt::Key_Right, Qt::Key_Up, Qt::Key_Left};

    // 时间显示
    labHour = new QLabel("00", this);
    labMin = new QLabel("00", this);
    labSec = new QLabel("00", this);
    labHour->setFont(timeFont); labMin->setFont(timeFont); labSec->setFont(timeFont);
    labHour->setAlignment(Qt::AlignCenter); labMin->setAlignment(Qt::AlignCenter); labSec->setAlignment(Qt::AlignCenter);

    // 按钮
    btnConfirm = new QPushButton("", this);
    btnQuit = new QPushButton("", this);
    btnConfirm->setFixedSize(100,40); btnQuit->setFixedSize(100,40);
    btnQuit->setStyleSheet("background-color:#2d3436; color:white; border-radius:5px;");
    btnConfirm->setStyleSheet("background-color:#f1f2f6; color:#2d3436; border-radius:5px;");

    // 结果标签
    labResult = new QLabel("", this);
    labResult->setFont(QFont("Arial",14));
    labResult->setStyleSheet("color:green;");

    // 创建箭头
    auto createArrows = [&](const QVector<Qt::Key>& seq){
        QVector<QLabel*> list;
        for(auto k : seq){
            QLabel* lab = new QLabel(this);
            lab->setFont(QFont("Arial",20));
            lab->setStyleSheet(COL_NORMAL);
            switch(k){
                case Qt::Key_Up: lab->setText("↑"); break;
                case Qt::Key_Down: lab->setText("↓"); break;
                case Qt::Key_Left: lab->setText("←"); break;
                case Qt::Key_Right: lab->setText("→"); break;
            }
            list.append(lab);
        }
        return list;
    };
    labelsHour = createArrows(seqHour);
    labelsMin  = createArrows(seqMin);
    labelsSec  = createArrows(seqSec);

    // 布局
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(30,30,30,30);
    mainLayout->setSpacing(15);

    QHBoxLayout *timeLayout = new QHBoxLayout;
    timeLayout->addStretch();
    timeLayout->addWidget(labHour);
    timeLayout->addWidget(new QLabel(":"));
    timeLayout->addWidget(labMin);
    timeLayout->addWidget(new QLabel(":"));
    timeLayout->addWidget(labSec);
    timeLayout->addStretch();
    mainLayout->addLayout(timeLayout);

    QHBoxLayout *btnLayout = new QHBoxLayout;
    btnLayout->setSpacing(20); btnLayout->setAlignment(Qt::AlignCenter);
    btnLayout->addWidget(btnConfirm); btnLayout->addWidget(btnQuit);
    mainLayout->addLayout(btnLayout);

    mainLayout->addWidget(labResult,0,Qt::AlignCenter);

    QHBoxLayout *hLy = new QHBoxLayout; hLy->addStretch(); for(auto l:labelsHour)hLy->addWidget(l); hLy->addStretch();
    QHBoxLayout *mLy = new QHBoxLayout; mLy->addStretch(); for(auto l:labelsMin)mLy->addWidget(l); mLy->addStretch();
    QHBoxLayout *sLy = new QHBoxLayout; sLy->addStretch(); for(auto l:labelsSec)sLy->addWidget(l); sLy->addStretch();
    mainLayout->addLayout(hLy); mainLayout->addLayout(mLy); mainLayout->addLayout(sLy);

    // 信号
    connect(btnConfirm, &QPushButton::clicked, this, &TimePicker::showFinalTime);
    connect(btnQuit, &QPushButton::clicked, qApp, &QApplication::quit);
    updateTimeUI();
}

void TimePicker::updateTimeUI() {
    labHour->setText(QString("%1").arg(hourVal,2,10,QChar('0')));
    labMin->setText(QString("%1").arg(minVal,2,10,QChar('0')));
    labSec->setText(QString("%1").arg(secVal,2,10,QChar('0')));
}

void TimePicker::showEvent(QShowEvent *event) {
    this->setFocus();
    QWidget::showEvent(event);
}

void TimePicker::resetAllSequence() {
    for(auto l:labelsHour) l->setStyleSheet(COL_NORMAL);
    for(auto l:labelsMin) l->setStyleSheet(COL_NORMAL);
    for(auto l:labelsSec) l->setStyleSheet(COL_NORMAL);
    stepH=stepM=stepS=0; unlockIndex=-1;
    this->setFocus();
}

void TimePicker::showFinalTime() {
    labResult->setText(QString("%1:%2:%3").arg(labHour->text()).arg(labMin->text()).arg(labSec->text()));
}

void TimePicker::keyPressEvent(QKeyEvent *event)
{
    Qt::Key key = (Qt::Key)event->key();
    if(key != Qt::Key_Up && key != Qt::Key_Down && key != Qt::Key_Left && key != Qt::Key_Right) return;
    if(unlockIndex != -1) return;

    // 解锁逻辑
    bool hMatch = (stepH < seqHour.size() && key == seqHour[stepH]);
    bool mMatch = (stepM < seqMin.size() && key == seqMin[stepM]);
    bool sMatch = (stepS < seqSec.size() && key == seqSec[stepS]);

    hMatch ? stepH++ : stepH=0;
    mMatch ? stepM++ : stepM=0;
    sMatch ? stepS++ : stepS=0;

    int max = std::max({stepH, stepM, stepS});
    bool keepH = (stepH == max && max>0);
    bool keepM = (stepM == max && max>0);
    bool keepS = (stepS == max && max>0);

    if(!keepH){ for(auto l:labelsHour) l->setStyleSheet(COL_NORMAL); stepH=0; }
    else for(int i=0;i<stepH;i++) labelsHour[i]->setStyleSheet(COL_RIGHT);

    if(!keepM){ for(auto l:labelsMin) l->setStyleSheet(COL_NORMAL); stepM=0; }
    else for(int i=0;i<stepM;i++) labelsMin[i]->setStyleSheet(COL_RIGHT);

    if(!keepS){ for(auto l:labelsSec) l->setStyleSheet(COL_NORMAL); stepS=0; }
    else for(int i=0;i<stepS;i++) labelsSec[i]->setStyleSheet(COL_RIGHT);

    // 解锁弹出窗口
    if(stepH == seqHour.size() || stepM == seqMin.size() || stepS == seqSec.size()) {
        unlockIndex = rand()%3;
        AdjustWindow w(unlockIndex, this);
        w.exec();

        int add = w.getCorrectCount();
        switch(unlockIndex){
        case 0: hourVal = 0;hourVal += add; if(hourVal>23) hourVal=0; break;
        case 1: minVal = 0;minVal += add; if(minVal>59) minVal=0; break;
        case 2: secVal = 0;secVal += add; if(secVal>59) secVal=0; break;
        }
        updateTimeUI();
        resetAllSequence();
    }

    this->setFocus();
}

int main(int argc, char *argv[]) {
    QApplication a(argc,  argv);
    TimePicker w;
    w.show();
    return a.exec();
}