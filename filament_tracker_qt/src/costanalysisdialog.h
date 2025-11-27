#ifndef COSTANALYSISDIALOG_H
#define COSTANALYSISDIALOG_H

#include <QDialog>
#include <QLabel>
#include <QPushButton>
#include <QGroupBox>
#include <QGridLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTableWidget>
#include <QHeaderView>
#include <QScrollArea>
#ifdef HAVE_CHARTS
#include <QChart>
#include <QChartView>
#include <QBarSeries>
#include <QBarSet>
#include <QPieSeries>
#include <QPieSlice>
#endif

#include "database.h"

class CostAnalysisDialog : public QDialog
{
    Q_OBJECT

public:
    explicit CostAnalysisDialog(Database *database, QWidget *parent = nullptr);
    ~CostAnalysisDialog();

private slots:
    void onRefresh();
    void onExportChart();

private:
    void setupUI();
    void updateAnalysis();
    void createCharts();
    void updateStatistics();
    void updateComparison();
    void updateDetailedList();

    // Statistics labels
    QLabel *m_totalValueLabel;
    QLabel *m_totalWeightLabel;
    QLabel *m_avgCostLabel;
    QLabel *m_filamentCountLabel;
    
    // Comparison labels
    QLabel *m_cheapestLabel;
    QLabel *m_expensiveLabel;
    
    // Charts
    QChartView *m_costChartView;
    QChartView *m_distributionChartView;
    
    // Detailed list
    QTableWidget *m_detailedTable;
    
    // Buttons
    QPushButton *m_refreshButton;
    QPushButton *m_exportButton;
    QPushButton *m_closeButton;
    
    // Database
    Database *m_database;
    
    // Data
    Database::CostAnalysis m_analysis;
};

#endif // COSTANALYSISDIALOG_H
