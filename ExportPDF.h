#ifndef EXPORTPDF_H
#define EXPORTPDF_H

#include <QString>
#include <QChartView>

class ExportPDF {
public:
    static void generateReport(const QString &jsonString, QChartView *chartView);
};

#endif // EXPORTPDF_H
