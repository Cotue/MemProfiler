#include "ExportPDF.h"
#include <QPdfWriter>
#include <QPainter>
#include <QFileDialog>
#include <QDateTime>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QMessageBox>
#include <QDir>
#include "ExportPDF.h"
#include <QFileDialog>
#include <QPdfWriter>
#include <QPainter>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QDateTime>
#include <QFont>
#include <QFontMetrics>
#include <QImage>
#include <QDir>

void ExportPDF::generateReport(const QString &jsonData, QChartView *chartView) {
    QString filePath = QFileDialog::getSaveFileName(nullptr, "Guardar reporte PDF", QDir::homePath() + "/MemProfiler_Reporte.pdf", "Archivos PDF (*.pdf)");
    if (filePath.isEmpty()) return;

    QPdfWriter pdf(filePath);
    pdf.setPageSize(QPageSize(QPageSize::A4));
    pdf.setResolution(300);

    QPainter painter(&pdf);
    painter.setRenderHint(QPainter::Antialiasing);

    const int margin = 50;
    QRectF pageRect = pdf.pageLayout().paintRectPixels(pdf.resolution());
    int y = margin;

    // === ENCABEZADO ===
    QFont headerFont("Helvetica", 18, QFont::Bold);
    painter.setFont(headerFont);
    painter.drawText(margin, y, "📊 Reporte de Perfil de Memoria");
    y += 40;

    QFont subFont("Helvetica", 10);
    painter.setFont(subFont);
    painter.drawText(margin, y, "Fecha de generación: " + QDateTime::currentDateTime().toString("dd/MM/yyyy hh:mm:ss"));
    y += 30;

    painter.setPen(Qt::gray);
    painter.drawLine(margin, y, pageRect.width() - margin, y);
    y += 30;
    painter.setPen(Qt::black);

    // === ANALIZAR JSON ===
    QJsonDocument doc = QJsonDocument::fromJson(jsonData.toUtf8());
    if (!doc.isArray()) {
        painter.drawText(margin, y, "Error: no se pudieron leer los datos JSON.");
        painter.end();
        return;
    }

    QJsonArray arr = doc.array();
    QMap<QString, int> typeBytes;
    int totalLeaks = arr.size();
    int totalBytes = 0;

    for (auto val : arr) {
        QJsonObject obj = val.toObject();
        QString type = obj["type"].toString();
        int size = obj["size"].toInt();
        typeBytes[type] += size;
        totalBytes += size;
    }

    // === RESUMEN GENERAL ===
    QFont sectionFont("Helvetica", 14, QFont::Bold);
    painter.setFont(sectionFont);
    painter.drawText(margin, y, "Resumen general");
    y += 30;

    QFont textFont("Helvetica", 11);
    painter.setFont(textFont);
    painter.drawText(margin, y, QString("• Leaks totales reportados: %1").arg(totalLeaks));
    y += 20;
    painter.drawText(margin, y, QString("• Memoria total usada: %1 bytes").arg(totalBytes));
    y += 40;

    painter.setPen(Qt::gray);
    painter.drawLine(margin, y, pageRect.width() - margin, y);
    painter.setPen(Qt::black);
    y += 30;

    // === TABLA DE TIPOS ===
    painter.setFont(sectionFont);
    painter.drawText(margin, y, "Uso de memoria por tipo");
    y += 30;

    QFontMetrics fm(textFont);
    painter.setFont(textFont);

    const int col1 = margin + 20;
    const int col2 = margin + 250;
    const int col3 = margin + 400;

    painter.setFont(QFont("Helvetica", 11, QFont::Bold));
    painter.drawText(col1, y, "Tipo");
    painter.drawText(col2, y, "Bytes");
    painter.drawText(col3, y, "Porcentaje");
    painter.setFont(textFont);
    y += 25;

    painter.setPen(Qt::gray);
    painter.drawLine(margin, y, pageRect.width() - margin, y);
    painter.setPen(Qt::black);
    y += 15;

    for (auto it = typeBytes.begin(); it != typeBytes.end(); ++it) {
        double pct = totalBytes > 0 ? (100.0 * it.value() / totalBytes) : 0.0;
        painter.drawText(col1, y, it.key());
        painter.drawText(col2, y, QString::number(it.value()));
        painter.drawText(col3, y, QString::number(pct, 'f', 2) + "%");
        y += 20;
    }

    y += 30;

    painter.setPen(Qt::gray);
    painter.drawLine(margin, y, pageRect.width() - margin, y);
    painter.setPen(Qt::black);
    y += 30;

    // === GRÁFICO ===
    painter.setFont(sectionFont);
    painter.drawText(margin, y, "Gráfico de uso de memoria");
    y += 30;

    QImage chartImage = chartView->grab().toImage();
    QRect chartRect(margin, y, pageRect.width() - 2 * margin, 300);
    painter.drawImage(chartRect, chartImage);
    y += 330;

    // === PIE DE PÁGINA ===
    painter.setFont(QFont("Helvetica", 9));
    painter.setPen(Qt::gray);
    painter.drawText(margin, pageRect.height() - margin / 2, "Generado automáticamente por MemProfiler GUI");

    painter.end();
}
