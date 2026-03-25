#include "widget.h"
#include "./ui_widget.h"

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
    df = new DataFetch(this);
    connect(df,&DataFetch::onWNumber,this,&Widget::onWNumber);
    df->fetchWeeks();
}

Widget::~Widget()
{
    delete ui;
}

void Widget::onWNumber(int week)
{

        ui->teProba->setText(QString::number(week));



}
