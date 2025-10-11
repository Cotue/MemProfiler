#pragma once
#include <QWidget>
#include <QLabel>
#include <QVBoxLayout>
#include <unordered_map>
#include <QObject>

class StatsWidget : public QWidget {
    Q_OBJECT
public:
    explicit StatsWidget(QWidget *parent = nullptr);

public slots:
    void updateStats(const std::unordered_map<QString, int> &typeBytes);

private:
    QLabel *leaksLabel;
    QLabel *bytesLabel;
    QVBoxLayout *layout;
    std::unordered_map<QString, QLabel*> typeLabels;
};
