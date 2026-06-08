#include "trainingscreen.h"
#include "ui_trainingscreen.h"

#include <QGridLayout>
#include <QPushButton>
#include <QFont>

static const QList<QStringList> KEY_ROWS = {
    {"`","1","2","3","4","5","6","7","8","9","0","-","=","←"},
    {"Tab","Q","W","E","R","T","Y","U","I","O","P","[","]"},
    {"Caps","A","S","D","F","G","H","J","K","L",";","↵"},
    {"⇧","Z","X","C","V","B","N","M",",",".","/","⇧"},
    {"Ctrl","","Space","","Ctrl"}
};

TrainingScreen::TrainingScreen(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::TrainingScreen)
{
    ui->setupUi(this);

    // Style info bar
    ui->frameInfoBar->setStyleSheet("QFrame { background: #f0f0f0; border-bottom: 1px solid #ccc; }");

    // Style text area
    ui->frameTextArea->setStyleSheet("QFrame { background: white; }");
    QFont textFont("Courier New", 14);
    ui->labelPrevLine->setFont(textFont);
    ui->labelCurrLine->setFont(textFont);
    ui->labelPrevLine->setStyleSheet("color: #999;");
    ui->labelCurrLine->setStyleSheet("color: #222;");

    ui->labelPrevLine->setText("jfj j jff ffjjjj fjjf fjjj jjjjjjj");
    ui->labelCurrLine->setText(
        "<span style='background:#cfe8ff;'>jfj j jff ffjjjj </span>"
        "<span style='background:#ffe08a; font-weight:bold;'>F</span>"
        "<span>jn ffj</span>"
    );

    // Build virtual keyboard
    QGridLayout *kbGrid = new QGridLayout();
    kbGrid->setSpacing(3);

    for (int row = 0; row < KEY_ROWS.size(); ++row) {
        int col = 0;
        for (const QString &key : KEY_ROWS[row]) {
            if (key.isEmpty()) {
                // spacebar
                QPushButton *space = new QPushButton("Space");
                space->setObjectName("key_Space");
                space->setMinimumWidth(200);
                kbGrid->addWidget(space, row, col, 1, 5);
                col += 5;
                continue;
            }
            QPushButton *btn = new QPushButton(key);
            btn->setObjectName("key_" + key);
            btn->setFocusPolicy(Qt::NoFocus);
            if (key.length() > 1) {
                btn->setMinimumWidth(48);
            } else {
                btn->setMinimumWidth(32);
                btn->setMaximumWidth(40);
            }
            btn->setMinimumHeight(30);
            btn->setMaximumHeight(36);
            kbGrid->addWidget(btn, row, col);
            ++col;
        }
    }

    ui->frameKeyboard->layout()->addItem(kbGrid);
    ui->frameKeyboard->setStyleSheet("QFrame { background: #e8e8e8; border-top: 1px solid #ccc; }");
}

TrainingScreen::~TrainingScreen()
{
    delete ui;
}
