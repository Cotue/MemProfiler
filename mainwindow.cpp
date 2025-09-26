#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QTimer> // Para medir tiempo
#include <QRandomGenerator> // simular datos en memoria, luego se cambia

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Darle layout al contenedor, ya que está en el StackedWidget
    if (!ui->wGrafica->layout()) {
        QVBoxLayout *layout = new QVBoxLayout(ui->wGrafica);
        ui->wGrafica->setLayout(layout);
    }

    // Conectar selección del menú
    connect(ui->listWidget, &QListWidget::currentRowChanged,
            ui->stackedWidget, &QStackedWidget::setCurrentIndex);
    ui->listWidget->setCurrentRow(0);

    // Para la gráfica
    // Serie de datos
    series = new QLineSeries();

    // Gráfico
    chart = new QChart();
    chart->legend()->hide();
    chart->addSeries(series);
    chart->setTitle("Uso de memoria en el tiempo");

    // Para los ejes
    ejeX = new QValueAxis();
    ejeX->setTitleText("Tiempo (s)");
    ejeX->setRange(0, 12); // 12 segundos visibles

    ejeY = new QValueAxis();
    ejeY->setTitleText("Memoria (MB)");
    ejeY->setRange(0,300);

    chart->addAxis(ejeX, Qt::AlignBottom);
    chart->addAxis(ejeY, Qt::AlignLeft);
    series->attachAxis(ejeX);
    series->attachAxis(ejeY);

    // Crear el ChartView y agregarlo al layout del Widget que lo contiene: wGrafica.
    QChartView *chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);
    ui->wGrafica->layout()->addWidget(chartView);

    // Timer para actualizar datos
    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, [=]() {
        tiempo += 0.5; // cada 500ms
        // El generador de datos se debe reemplazar con los datos recolectados del proyecto a analizar.
        qreal memoria = QRandomGenerator::global()->bounded(50, 150); // simula datos
        series->append(tiempo, memoria);

        //Mueve el eje X si se pasa de 12 s.
        if (tiempo > 12) {
            ejeX->setRange(tiempo -12, tiempo);
        }
    });

    timer->start(500);
}

MainWindow::~MainWindow()
{
    delete ui;
}
