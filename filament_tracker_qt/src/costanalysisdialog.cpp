#include "costanalysisdialog.h"
#include <QMessageBox>
#include <QFileDialog>
#include <QStandardPaths>
#include <QDebug>

CostAnalysisDialog::CostAnalysisDialog(Database *database, QWidget *parent)
    : QDialog(parent)
    , m_totalValueLabel(nullptr)
    , m_totalWeightLabel(nullptr)
    , m_avgCostLabel(nullptr)
    , m_filamentCountLabel(nullptr)
    , m_cheapestLabel(nullptr)
    , m_expensiveLabel(nullptr)
    , m_costChartView(nullptr)
    , m_distributionChartView(nullptr)
    , m_detailedTable(nullptr)
    , m_refreshButton(nullptr)
    , m_exportButton(nullptr)
    , m_closeButton(nullptr)
    , m_database(database)
{
    setWindowTitle("💰 Cost Analysis");
    setModal(false);
    resize(1000, 700);
    
    setupUI();
    updateAnalysis();
}

CostAnalysisDialog::~CostAnalysisDialog()
{
}

void CostAnalysisDialog::setupUI()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    
    // Statistics section
    QGroupBox *statsGroup = new QGroupBox("📊 Statistics");
    QGridLayout *statsLayout = new QGridLayout(statsGroup);
    
    statsLayout->addWidget(new QLabel("Total Value:"), 0, 0);
    m_totalValueLabel = new QLabel("$0.00");
    m_totalValueLabel->setStyleSheet("font-weight: bold; font-size: 16px; color: #2ecc71;");
    statsLayout->addWidget(m_totalValueLabel, 0, 1);
    
    statsLayout->addWidget(new QLabel("Total Weight:"), 0, 2);
    m_totalWeightLabel = new QLabel("0g");
    m_totalWeightLabel->setStyleSheet("font-weight: bold; font-size: 16px; color: #3498db;");
    statsLayout->addWidget(m_totalWeightLabel, 0, 3);
    
    statsLayout->addWidget(new QLabel("Average Cost/g:"), 1, 0);
    m_avgCostLabel = new QLabel("$0.0000/g");
    m_avgCostLabel->setStyleSheet("font-weight: bold; font-size: 16px; color: #f39c12;");
    statsLayout->addWidget(m_avgCostLabel, 1, 1);
    
    statsLayout->addWidget(new QLabel("Filaments with Cost Data:"), 1, 2);
    m_filamentCountLabel = new QLabel("0");
    m_filamentCountLabel->setStyleSheet("font-weight: bold; font-size: 16px; color: #9b59b6;");
    statsLayout->addWidget(m_filamentCountLabel, 1, 3);
    
    mainLayout->addWidget(statsGroup);
    
    // Comparison section
    QGroupBox *comparisonGroup = new QGroupBox("🏆 Best Value Comparison");
    QHBoxLayout *comparisonLayout = new QHBoxLayout(comparisonGroup);
    
    // Cheapest filament
    QGroupBox *cheapestGroup = new QGroupBox("💚 Cheapest Filament");
    QVBoxLayout *cheapestLayout = new QVBoxLayout(cheapestGroup);
    
    m_cheapestLabel = new QLabel("N/A");
    m_cheapestLabel->setWordWrap(true);
    cheapestLayout->addWidget(m_cheapestLabel);
    
    // Most expensive filament
    QGroupBox *expensiveGroup = new QGroupBox("💸 Most Expensive Filament");
    QVBoxLayout *expensiveLayout = new QVBoxLayout(expensiveGroup);
    
    m_expensiveLabel = new QLabel("N/A");
    m_expensiveLabel->setWordWrap(true);
    expensiveLayout->addWidget(m_expensiveLabel);
    
    comparisonLayout->addWidget(cheapestGroup);
    comparisonLayout->addWidget(expensiveGroup);
    
    mainLayout->addWidget(comparisonGroup);
    
    // Charts section
    QGroupBox *chartsGroup = new QGroupBox("📈 Visual Analysis");
    QHBoxLayout *chartsLayout = new QHBoxLayout(chartsGroup);
    
    // Cost per gram chart
    QGroupBox *costChartGroup = new QGroupBox("Cost per Gram by Filament");
    QVBoxLayout *costChartLayout = new QVBoxLayout(costChartGroup);
    
    m_costChartView = new QChartView();
    m_costChartView->setRenderHint(QPainter::Antialiasing);
    m_costChartView->setMinimumHeight(300);
    costChartLayout->addWidget(m_costChartView);
    
    // Distribution chart
    QGroupBox *distChartGroup = new QGroupBox("Distribution by Filament Type");
    QVBoxLayout *distChartLayout = new QVBoxLayout(distChartGroup);
    
    m_distributionChartView = new QChartView();
    m_distributionChartView->setRenderHint(QPainter::Antialiasing);
    m_distributionChartView->setMinimumHeight(300);
    distChartLayout->addWidget(m_distributionChartView);
    
    chartsLayout->addWidget(costChartGroup);
    chartsLayout->addWidget(distChartGroup);
    
    mainLayout->addWidget(chartsGroup);
    
    // Detailed list
    QGroupBox *detailedGroup = new QGroupBox("📋 Detailed Cost Analysis");
    QVBoxLayout *detailedLayout = new QVBoxLayout(detailedGroup);
    
    m_detailedTable = new QTableWidget();
    m_detailedTable->setColumnCount(6);
    QStringList headers = {"Filament", "Weight", "Cost", "Cost/g", "Spools", "Total Value"};
    m_detailedTable->setHorizontalHeaderLabels(headers);
    m_detailedTable->horizontalHeader()->setStretchLastSection(true);
    m_detailedTable->verticalHeader()->setVisible(false);
    m_detailedTable->setAlternatingRowColors(true);
    
    // Set column widths
    m_detailedTable->setColumnWidth(0, 200);  // Filament
    m_detailedTable->setColumnWidth(1, 80);   // Weight
    m_detailedTable->setColumnWidth(2, 80);   // Cost
    m_detailedTable->setColumnWidth(3, 80);   // Cost/g
    m_detailedTable->setColumnWidth(4, 70);   // Spools
    m_detailedTable->setColumnWidth(5, 100);  // Total Value
    
    detailedLayout->addWidget(m_detailedTable);
    
    mainLayout->addWidget(detailedGroup);
    
    // Buttons
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addStretch();
    
    m_refreshButton = new QPushButton("🔄 Refresh");
    buttonLayout->addWidget(m_refreshButton);
    
    m_exportButton = new QPushButton("📊 Export Chart");
    buttonLayout->addWidget(m_exportButton);
    
    m_closeButton = new QPushButton("❌ Close");
    buttonLayout->addWidget(m_closeButton);
    
    mainLayout->addLayout(buttonLayout);
    
    // Connect signals
    connect(m_refreshButton, &QPushButton::clicked, this, &CostAnalysisDialog::onRefresh);
    connect(m_exportButton, &QPushButton::clicked, this, &CostAnalysisDialog::onExportChart);
    connect(m_closeButton, &QPushButton::clicked, this, &QDialog::accept);
}

void CostAnalysisDialog::updateAnalysis()
{
    m_analysis = m_database->getCostAnalysis();
    
    updateStatistics();
    updateComparison();
    createCharts();
    updateDetailedList();
}

void CostAnalysisDialog::updateStatistics()
{
    m_totalValueLabel->setText(QString("$%1").arg(m_analysis.totalValue, 0, 'f', 2));
    m_totalWeightLabel->setText(QString("%1g (%2kg)")
        .arg(m_analysis.totalWeight, 0, 'f', 0)
        .arg(m_analysis.totalWeight / 1000.0, 0, 'f', 1));
    m_avgCostLabel->setText(QString("$%1/g").arg(m_analysis.averageCostPerGram, 0, 'f', 4));
    m_filamentCountLabel->setText(QString::number(m_analysis.filamentsWithCosts));
}

void CostAnalysisDialog::updateComparison()
{
    if (m_analysis.filamentsWithCosts > 0) {
        const Database::Filament &cheapest = m_analysis.cheapestFilament;
        const Database::Filament &expensive = m_analysis.mostExpensiveFilament;
        
        double cheapestCostPerGram = cheapest.spoolCost / cheapest.spoolWeight;
        double expensiveCostPerGram = expensive.spoolCost / expensive.spoolWeight;
        
        m_cheapestLabel->setText(QString(
            "<b>%1 %2</b><br>"
            "(%3)<br>"
            "Cost per gram: <span style='color: green;'>$%4</span><br>"
            "Spool: %5g for $%6"
        ).arg(cheapest.brand).arg(cheapest.color)
         .arg(cheapest.filamentType)
         .arg(cheapestCostPerGram, 0, 'f', 4)
         .arg(cheapest.spoolWeight, 0, 'f', 0)
         .arg(cheapest.spoolCost, 0, 'f', 2));
        
        m_expensiveLabel->setText(QString(
            "<b>%1 %2</b><br>"
            "(%3)<br>"
            "Cost per gram: <span style='color: red;'>$%4</span><br>"
            "Spool: %5g for $%6"
        ).arg(expensive.brand).arg(expensive.color)
         .arg(expensive.filamentType)
         .arg(expensiveCostPerGram, 0, 'f', 4)
         .arg(expensive.spoolWeight, 0, 'f', 0)
         .arg(expensive.spoolCost, 0, 'f', 2));
    } else {
        m_cheapestLabel->setText("No cost data available");
        m_expensiveLabel->setText("No cost data available");
    }
}

void CostAnalysisDialog::createCharts()
{
    // Create cost per gram bar chart
    if (m_analysis.allFilaments.isEmpty()) {
        m_costChartView->setChart(new QChart());
        m_distributionChartView->setChart(new QChart());
        return;
    }
    
    // Cost per gram chart
    QBarSeries *costSeries = new QBarSeries();
    QBarSet *costSet = new QBarSet("Cost per Gram");
    
    QStringList categories;
    for (const Database::Filament &filament : m_analysis.allFilaments) {
        QString name = QString("%1 %2").arg(filament.brand).arg(filament.color);
        categories << name;
        
        double costPerGram = filament.spoolCost / filament.spoolWeight;
        *costSet << costPerGram;
    }
    
    costSeries->append(costSet);
    
    QChart *costChart = new QChart();
    costChart->addSeries(costSeries);
    costChart->setTitle("Cost per Gram by Filament");
    
    QBarCategoryAxis *axisX = new QBarCategoryAxis();
    axisX->append(categories);
    costChart->addAxis(axisX, Qt::AlignBottom);
    costSeries->attachAxis(axisX);
    
    QValueAxis *axisY = new QValueAxis();
    axisY->setTitleText("Cost ($/g)");
    costChart->addAxis(axisY, Qt::AlignLeft);
    costSeries->attachAxis(axisY);
    
    m_costChartView->setChart(costChart);
    
    // Distribution pie chart
    QPieSeries *distributionSeries = new QPieSeries();
    
    QMap<QString, int> typeCounts;
    for (const Database::Filament &filament : m_analysis.allFilaments) {
        typeCounts[filament.filamentType] += filament.spoolCount;
    }
    
    QList<QColor> colors = {QColor("#3498db"), QColor("#e74c3c"), QColor("#2ecc71"), 
                           QColor("#f39c12"), QColor("#9b59b6"), QColor("#1abc9c")};
    int colorIndex = 0;
    
    for (auto it = typeCounts.begin(); it != typeCounts.end(); ++it) {
        QPieSlice *slice = distributionSeries->append(it.key(), it.value());
        slice->setBrush(colors[colorIndex % colors.size()]);
        slice->setLabelVisible(true);
        colorIndex++;
    }
    
    QChart *distributionChart = new QChart();
    distributionChart->addSeries(distributionSeries);
    distributionChart->setTitle("Distribution by Filament Type");
    distributionChart->legend()->show();
    
    m_distributionChartView->setChart(distributionChart);
}

void CostAnalysisDialog::updateDetailedList()
{
    m_detailedTable->setRowCount(m_analysis.allFilaments.size());
    
    for (int row = 0; row < m_analysis.allFilaments.size(); ++row) {
        const Database::Filament &filament = m_analysis.allFilaments[row];
        
        QString filamentName = QString("%1 %2 (%3)").arg(filament.brand).arg(filament.color).arg(filament.filamentType);
        m_detailedTable->setItem(row, 0, new QTableWidgetItem(filamentName));
        m_detailedTable->setItem(row, 1, new QTableWidgetItem(QString("%1g").arg(filament.spoolWeight, 0, 'f', 0)));
        m_detailedTable->setItem(row, 2, new QTableWidgetItem(QString("$%1").arg(filament.spoolCost, 0, 'f', 2)));
        m_detailedTable->setItem(row, 3, new QTableWidgetItem(QString("$%1").arg(filament.spoolCost / filament.spoolWeight, 0, 'f', 4)));
        m_detailedTable->setItem(row, 4, new QTableWidgetItem(QString::number(filament.spoolCount)));
        m_detailedTable->setItem(row, 5, new QTableWidgetItem(QString("$%1").arg(filament.spoolCost * filament.spoolCount, 0, 'f', 2)));
    }
}

void CostAnalysisDialog::onRefresh()
{
    updateAnalysis();
}

void CostAnalysisDialog::onExportChart()
{
    QString defaultPath = QStandardPaths::writableLocation(QStandardPaths::DesktopLocation);
    QString filename = QFileDialog::getSaveFileName(this, "Export Cost Analysis Chart", 
        defaultPath + "/cost_analysis_chart.png", "PNG Images (*.png)");
    
    if (!filename.isEmpty()) {
        // Export the cost chart as PNG
        QPixmap pixmap = m_costChartView->grab();
        if (pixmap.save(filename)) {
            QMessageBox::information(this, "Export Successful", 
                QString("Chart exported to:\n%1").arg(filename));
        } else {
            QMessageBox::critical(this, "Export Failed", "Failed to export chart");
        }
    }
}
