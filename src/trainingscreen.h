#pragma once

#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui { class TrainingScreen; }
QT_END_NAMESPACE

class TrainingScreen : public QWidget
{
    Q_OBJECT

public:
    explicit TrainingScreen(QWidget *parent = nullptr);
    ~TrainingScreen();

signals:
    void trainingFinished();

private:
    Ui::TrainingScreen *ui;
};
