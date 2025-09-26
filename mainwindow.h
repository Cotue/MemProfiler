#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QtCharts/QChart>
#include <QtCharts/QChartView>
#include <QtCharts/QLineSeries>
#include <QtCharts/QValueAxis>


QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;

    //Para la gráfica o línea de tiempo.
    QChart *chart;
    QLineSeries *series;
    QValueAxis *ejeX;
    QValueAxis *ejeY;
    QTimer *timer;
    qreal tiempo = 0.0;
};
#endif // MAINWINDOW_H
