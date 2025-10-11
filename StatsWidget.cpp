#include "StatsWidget.h"

StatsWidget::StatsWidget(QWidget *parent) : QWidget(parent) {
    layout = new QVBoxLayout(this);

    leaksLabel = new QLabel("Leaks totales: 0");
    bytesLabel = new QLabel("Bytes totales: 0");

    layout->addWidget(leaksLabel);
    layout->addWidget(bytesLabel);
    layout->addSpacing(10);

    setLayout(layout);
}

void StatsWidget::updateStats(const std::unordered_map<QString, int> &typeBytes) {
    int totalBytes = 0;
    for (auto &[type, bytes] : typeBytes)
        totalBytes += bytes;

    leaksLabel->setText(QString("Leaks totales: %1").arg(typeBytes.size()));
    bytesLabel->setText(QString("Bytes totales: %1").arg(totalBytes));

    // Actualizar etiquetas por tipo
    for (auto &[type, bytes] : typeBytes) {
        if (typeLabels.find(type) == typeLabels.end()) {
            QLabel *lbl = new QLabel(this);
            layout->addWidget(lbl);
            typeLabels[type] = lbl;
        }
        typeLabels[type]->setText(QString("%1: %2 bytes").arg(type).arg(bytes));
    }
}
