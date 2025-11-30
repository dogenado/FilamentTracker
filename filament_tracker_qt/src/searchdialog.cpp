#include "searchdialog.h"
#include <QMessageBox>
#include <QFileDialog>
#include <QStandardPaths>
#include <QHeaderView>
#include <QKeySequence>
#include <QShortcut>

SearchDialog::SearchDialog(Database *database, QWidget *parent)
    : QDialog(parent)
    , m_searchLineEdit(nullptr)
    , m_searchButton(nullptr)
    , m_clearButton(nullptr)
    , m_exportButton(nullptr)
    , m_resultCountLabel(nullptr)
    , m_filterGroup(nullptr)
    , m_brandFilterCombo(nullptr)
    , m_typeFilterCombo(nullptr)
    , m_currencyFilterCombo(nullptr)
    , m_minSpoolsSpinBox(nullptr)
    , m_maxSpoolsSpinBox(nullptr)
    , m_minWeightSpinBox(nullptr)
    , m_maxWeightSpinBox(nullptr)
    , m_minCostSpinBox(nullptr)
    , m_maxCostSpinBox(nullptr)
    , m_hasCostDataCheckBox(nullptr)
    , m_hasPrintSettingsCheckBox(nullptr)
    , m_resultsTable(nullptr)
    , m_statusLabel(nullptr)
    , m_progressBar(nullptr)
    , m_database(database)
    , m_searchTimer(nullptr)
    , m_isSearching(false)
{
    setWindowTitle("🔍 Advanced Search");
    setModal(false);
    resize(1000, 600);
    
    setupUI();
    
    // Load all filaments for filtering
    m_allFilaments = m_database->getAllFilaments();
    populateFilterCombos();
    
    // Set up search timer for debounced search
    m_searchTimer = new QTimer(this);
    m_searchTimer->setSingleShot(true);
    m_searchTimer->setInterval(300); // 300ms delay
    connect(m_searchTimer, &QTimer::timeout, this, &SearchDialog::performSearch);
    
    // Initial search
    performSearch();
}

SearchDialog::~SearchDialog()
{
}

void SearchDialog::setupUI()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    
    // Search section
    QGroupBox *searchGroup = new QGroupBox("🔍 Search");
    QHBoxLayout *searchLayout = new QHBoxLayout(searchGroup);
    
    searchLayout->addWidget(new QLabel("Search:"));
    m_searchLineEdit = new QLineEdit();
    m_searchLineEdit->setPlaceholderText("Enter brand, color, or filament type...");
    searchLayout->addWidget(m_searchLineEdit);
    
    m_searchButton = new QPushButton("🔍 Search");
    m_searchButton->setDefault(true);
    searchLayout->addWidget(m_searchButton);
    
    m_clearButton = new QPushButton("🗑️ Clear");
    searchLayout->addWidget(m_clearButton);
    
    searchLayout->addStretch();
    m_resultCountLabel = new QLabel("0 results");
    searchLayout->addWidget(m_resultCountLabel);
    
    mainLayout->addWidget(searchGroup);
    
    // Filter section
    m_filterGroup = new QGroupBox("🔧 Filters");
    QGridLayout *filterLayout = new QGridLayout(m_filterGroup);
    
    // Brand filter
    filterLayout->addWidget(new QLabel("Brand:"), 0, 0);
    m_brandFilterCombo = new QComboBox();
    m_brandFilterCombo->setEditable(true);
    m_brandFilterCombo->addItem("All Brands");
    filterLayout->addWidget(m_brandFilterCombo, 0, 1);
    
    // Type filter
    filterLayout->addWidget(new QLabel("Type:"), 0, 2);
    m_typeFilterCombo = new QComboBox();
    m_typeFilterCombo->setEditable(true);
    m_typeFilterCombo->addItem("All Types");
    filterLayout->addWidget(m_typeFilterCombo, 0, 3);
    
    // Currency filter
    filterLayout->addWidget(new QLabel("Currency:"), 1, 0);
    m_currencyFilterCombo = new QComboBox();
    m_currencyFilterCombo->setEditable(true);
    m_currencyFilterCombo->addItem("All Currencies");
    filterLayout->addWidget(m_currencyFilterCombo, 1, 1);
    
    // Spool count range
    filterLayout->addWidget(new QLabel("Spool Count:"), 1, 2);
    QHBoxLayout *spoolLayout = new QHBoxLayout();
    m_minSpoolsSpinBox = new QSpinBox();
    m_minSpoolsSpinBox->setRange(0, 999);
    m_minSpoolsSpinBox->setValue(0);
    spoolLayout->addWidget(new QLabel("Min:"));
    spoolLayout->addWidget(m_minSpoolsSpinBox);
    
    m_maxSpoolsSpinBox = new QSpinBox();
    m_maxSpoolsSpinBox->setRange(0, 999);
    m_maxSpoolsSpinBox->setValue(999);
    spoolLayout->addWidget(new QLabel("Max:"));
    spoolLayout->addWidget(m_maxSpoolsSpinBox);
    filterLayout->addLayout(spoolLayout, 1, 3);
    
    // Weight range
    filterLayout->addWidget(new QLabel("Weight (g):"), 2, 0);
    QHBoxLayout *weightLayout = new QHBoxLayout();
    m_minWeightSpinBox = new QDoubleSpinBox();
    m_minWeightSpinBox->setRange(0.0, 99999.99);
    m_minWeightSpinBox->setValue(0.0);
    m_minWeightSpinBox->setDecimals(2);
    weightLayout->addWidget(new QLabel("Min:"));
    weightLayout->addWidget(m_minWeightSpinBox);
    
    m_maxWeightSpinBox = new QDoubleSpinBox();
    m_maxWeightSpinBox->setRange(0.0, 99999.99);
    m_maxWeightSpinBox->setValue(99999.99);
    m_maxWeightSpinBox->setDecimals(2);
    weightLayout->addWidget(new QLabel("Max:"));
    weightLayout->addWidget(m_maxWeightSpinBox);
    filterLayout->addLayout(weightLayout, 2, 1);
    
    // Cost range
    filterLayout->addWidget(new QLabel("Cost ($):"), 2, 2);
    QHBoxLayout *costLayout = new QHBoxLayout();
    m_minCostSpinBox = new QDoubleSpinBox();
    m_minCostSpinBox->setRange(0.0, 99999.99);
    m_minCostSpinBox->setValue(0.0);
    m_minCostSpinBox->setDecimals(2);
    costLayout->addWidget(new QLabel("Min:"));
    costLayout->addWidget(m_minCostSpinBox);
    
    m_maxCostSpinBox = new QDoubleSpinBox();
    m_maxCostSpinBox->setRange(0.0, 99999.99);
    m_maxCostSpinBox->setValue(99999.99);
    m_maxCostSpinBox->setDecimals(2);
    costLayout->addWidget(new QLabel("Max:"));
    costLayout->addWidget(m_maxCostSpinBox);
    filterLayout->addLayout(costLayout, 2, 3);
    
    // Checkboxes
    m_hasCostDataCheckBox = new QCheckBox("Has cost data");
    m_hasPrintSettingsCheckBox = new QCheckBox("Has print settings");
    filterLayout->addWidget(m_hasCostDataCheckBox, 3, 0);
    filterLayout->addWidget(m_hasPrintSettingsCheckBox, 3, 1);
    
    mainLayout->addWidget(m_filterGroup);
    
    // Results table
    QGroupBox *resultsGroup = new QGroupBox("📋 Search Results");
    QVBoxLayout *resultsLayout = new QVBoxLayout(resultsGroup);
    
    m_resultsTable = new QTableWidget();
    m_resultsTable->setColumnCount(13);
    QStringList headers = {"ID", "Brand", "Color", "Type", "Spools", "Weight", "Cost", "Cost/g", "Nozzle", "Bed", "Speed", "Layer", "Notes"};
    m_resultsTable->setHorizontalHeaderLabels(headers);
    m_resultsTable->horizontalHeader()->setStretchLastSection(true);
    m_resultsTable->verticalHeader()->setVisible(false);
    m_resultsTable->setAlternatingRowColors(true);
    m_resultsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_resultsTable->setSelectionMode(QAbstractItemView::SingleSelection);
    
    // Set column widths
    m_resultsTable->setColumnWidth(0, 50);   // ID
    m_resultsTable->setColumnWidth(1, 100);  // Brand
    m_resultsTable->setColumnWidth(2, 80);   // Color
    m_resultsTable->setColumnWidth(3, 70);   // Type
    m_resultsTable->setColumnWidth(4, 60);   // Spools
    m_resultsTable->setColumnWidth(5, 70);   // Weight
    m_resultsTable->setColumnWidth(6, 70);   // Cost
    m_resultsTable->setColumnWidth(7, 70);   // Cost/g
    m_resultsTable->setColumnWidth(8, 70);   // Nozzle
    m_resultsTable->setColumnWidth(9, 60);   // Bed
    m_resultsTable->setColumnWidth(10, 70);  // Speed
    m_resultsTable->setColumnWidth(11, 70);  // Layer
    m_resultsTable->setColumnWidth(12, 150); // Notes
    
    resultsLayout->addWidget(m_resultsTable);
    
    mainLayout->addWidget(resultsGroup);
    
    // Status and buttons
    QHBoxLayout *statusLayout = new QHBoxLayout();
    
    m_statusLabel = new QLabel("Ready");
    statusLayout->addWidget(m_statusLabel);
    
    statusLayout->addStretch();
    
    m_exportButton = new QPushButton("📊 Export Results");
    statusLayout->addWidget(m_exportButton);
    
    QPushButton *closeButton = new QPushButton("❌ Close");
    statusLayout->addWidget(closeButton);
    
    mainLayout->addLayout(statusLayout);
    
    // Progress bar
    m_progressBar = new QProgressBar();
    m_progressBar->setVisible(false);
    mainLayout->addWidget(m_progressBar);
    
    // Connect signals
    connect(m_searchButton, &QPushButton::clicked, this, &SearchDialog::onSearch);
    connect(m_clearButton, &QPushButton::clicked, this, &SearchDialog::onClear);
    connect(m_exportButton, &QPushButton::clicked, this, &SearchDialog::onExportResults);
    connect(closeButton, &QPushButton::clicked, this, &QDialog::accept);
    
    connect(m_searchLineEdit, &QLineEdit::textChanged, this, &SearchDialog::onSearchTextChanged);
    connect(m_resultsTable, &QTableWidget::cellDoubleClicked, this, &SearchDialog::onFilamentSelected);
    
    // Filter change connections
    connect(m_brandFilterCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &SearchDialog::onFilterChanged);
    connect(m_typeFilterCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &SearchDialog::onFilterChanged);
    connect(m_currencyFilterCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &SearchDialog::onFilterChanged);
    connect(m_minSpoolsSpinBox, QOverload<int>::of(&QSpinBox::valueChanged), this, &SearchDialog::onFilterChanged);
    connect(m_maxSpoolsSpinBox, QOverload<int>::of(&QSpinBox::valueChanged), this, &SearchDialog::onFilterChanged);
    connect(m_minWeightSpinBox, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, &SearchDialog::onFilterChanged);
    connect(m_maxWeightSpinBox, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, &SearchDialog::onFilterChanged);
    connect(m_minCostSpinBox, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, &SearchDialog::onFilterChanged);
    connect(m_maxCostSpinBox, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, &SearchDialog::onFilterChanged);
    connect(m_hasCostDataCheckBox, &QCheckBox::toggled, this, &SearchDialog::onFilterChanged);
    connect(m_hasPrintSettingsCheckBox, &QCheckBox::toggled, this, &SearchDialog::onFilterChanged);
    
    // Keyboard shortcuts
    new QShortcut(QKeySequence::Find, this, SLOT(onSearch()));
    new QShortcut(QKeySequence::Refresh, this, SLOT(onClear()));
}

void SearchDialog::populateFilterCombos()
{
    // Get unique values for filter combos
    QSet<QString> brands, types, currencies;
    
    for (const Database::Filament &filament : m_allFilaments) {
        brands.insert(filament.brand);
        types.insert(filament.filamentType);
        currencies.insert(filament.currency);
    }
    
    // Populate combos
    for (const QString &brand : brands) {
        m_brandFilterCombo->addItem(brand);
    }
    
    for (const QString &type : types) {
        m_typeFilterCombo->addItem(type);
    }
    
    for (const QString &currency : currencies) {
        m_currencyFilterCombo->addItem(currency);
    }
}

void SearchDialog::onSearch()
{
    performSearch();
}

void SearchDialog::onClear()
{
    m_searchLineEdit->clear();
    clearFilters();
    performSearch();
}

void SearchDialog::onExportResults()
{
    if (m_filteredFilaments.isEmpty()) {
        QMessageBox::information(this, "No Results", "No filaments to export");
        return;
    }
    
    QString defaultPath = QStandardPaths::writableLocation(QStandardPaths::DesktopLocation);
    QString filename = QFileDialog::getSaveFileName(this, "Export Search Results", 
        defaultPath + QString("/search_results_%1.csv").arg(QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss")),
        "CSV Files (*.csv)");
    
    if (!filename.isEmpty()) {
        QFile file(filename);
        if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QTextStream out(&file);
            
            // Write header
            out << "ID,Brand,Color,Type,Spools,Weight,Cost,Currency,Cost/g,Notes\n";
            
            // Write data
            for (const Database::Filament &filament : m_filteredFilaments) {
                QString costPerGram = filament.spoolWeight > 0 ? 
                    QString::number(filament.spoolCost / filament.spoolWeight, 'f', 4) : "";
                
                out << QString("%1,%2,%3,%4,%5,%6,%7,%8,%9,%10\n")
                    .arg(filament.id)
                    .arg(filament.brand)
                    .arg(filament.color)
                    .arg(filament.filamentType)
                    .arg(filament.spoolCount)
                    .arg(filament.spoolWeight)
                    .arg(filament.spoolCost)
                    .arg(filament.currency)
                    .arg(costPerGram)
                    .arg(QString(filament.notes).replace(",", ";")); // Escape commas in notes
            }
            
            file.close();
            QMessageBox::information(this, "Export Successful", 
                QString("Search results exported to:\n%1").arg(filename));
        } else {
            QMessageBox::critical(this, "Export Failed", "Failed to create file");
        }
    }
}

void SearchDialog::onFilamentSelected(int row, int column)
{
    if (row >= 0 && row < m_filteredFilaments.size()) {
        const Database::Filament &filament = m_filteredFilaments[row];
        
        QMessageBox::information(this, "Filament Details",
            QString("<b>%1 %2</b><br>"
                   "Type: %3<br>"
                   "Spools: %4<br>"
                   "Weight: %5g<br>"
                   "Cost: $%6 %7<br>"
                   "Cost per gram: %8<br>"
                   "Notes: %9")
            .arg(filament.brand).arg(filament.color)
            .arg(filament.filamentType)
            .arg(filament.spoolCount)
            .arg(filament.spoolWeight)
            .arg(filament.spoolCost).arg(filament.currency)
            .arg(filament.spoolWeight > 0 ? QString("$%1").arg(filament.spoolCost / filament.spoolWeight, 0, 'f', 4) : "N/A")
            .arg(filament.notes.isEmpty() ? "None" : filament.notes));
    }
}

void SearchDialog::onFilterChanged()
{
    // Restart search timer for debounced filtering
    m_searchTimer->start();
}

void SearchDialog::onSearchTextChanged(const QString &text)
{
    m_currentSearchText = text;
    // Restart search timer for debounced search
    m_searchTimer->start();
}

void SearchDialog::performSearch()
{
    if (m_isSearching) {
        return; // Prevent concurrent searches
    }
    
    m_isSearching = true;
    m_progressBar->setVisible(true);
    m_progressBar->setRange(0, 0); // Indeterminate progress
    m_statusLabel->setText("Searching...");
    
    // Use QTimer to allow UI to update
    QTimer::singleShot(10, this, [this]() {
        doSearch();
        m_isSearching = false;
        m_progressBar->setVisible(false);
        updateStatus();
    });
}

void SearchDialog::doSearch()
{
    m_filteredFilaments.clear();
    
    QString searchText = m_currentSearchText.trimmed().toLower();
    
    for (const Database::Filament &filament : m_allFilaments) {
        // Text search
        if (!searchText.isEmpty()) {
            QString filamentText = QString("%1 %2 %3").arg(filament.brand).arg(filament.color).arg(filament.filamentType).toLower();
            if (!filamentText.contains(searchText)) {
                continue;
            }
        }
        
        // Apply filters
        if (!passesFilters(filament)) {
            continue;
        }
        
        m_filteredFilaments.append(filament);
    }
    
    updateResults();
}

bool SearchDialog::passesFilters(const Database::Filament &filament)
{
    // Brand filter
    QString brandFilter = m_brandFilterCombo->currentText();
    if (brandFilter != "All Brands" && filament.brand != brandFilter) {
        return false;
    }
    
    // Type filter
    QString typeFilter = m_typeFilterCombo->currentText();
    if (typeFilter != "All Types" && filament.filamentType != typeFilter) {
        return false;
    }
    
    // Currency filter
    QString currencyFilter = m_currencyFilterCombo->currentText();
    if (currencyFilter != "All Currencies" && filament.currency != currencyFilter) {
        return false;
    }
    
    // Spool count range
    if (filament.spoolCount < m_minSpoolsSpinBox->value() || 
        filament.spoolCount > m_maxSpoolsSpinBox->value()) {
        return false;
    }
    
    // Weight range
    if (filament.spoolWeight < m_minWeightSpinBox->value() || 
        filament.spoolWeight > m_maxWeightSpinBox->value()) {
        return false;
    }
    
    // Cost range
    if (filament.spoolCost < m_minCostSpinBox->value() || 
        filament.spoolCost > m_maxCostSpinBox->value()) {
        return false;
    }
    
    // Has cost data filter
    if (m_hasCostDataCheckBox->isChecked() && 
        (filament.spoolWeight <= 0 || filament.spoolCost <= 0)) {
        return false;
    }
    
    // Has print settings filter
    if (m_hasPrintSettingsCheckBox->isChecked() && 
        (filament.nozzleTemp <= 0 && filament.bedTemp <= 0)) {
        return false;
    }
    
    return true;
}

void SearchDialog::updateResults()
{
    m_resultsTable->setRowCount(m_filteredFilaments.size());
    
    for (int row = 0; row < m_filteredFilaments.size(); ++row) {
        const Database::Filament &filament = m_filteredFilaments[row];
        
        m_resultsTable->setItem(row, 0, new QTableWidgetItem(QString::number(filament.id)));
        m_resultsTable->setItem(row, 1, new QTableWidgetItem(filament.brand));
        
        // Color column with swatch
        QWidget *colorWidget = new QWidget();
        QHBoxLayout *colorLayout = new QHBoxLayout(colorWidget);
        colorLayout->setContentsMargins(5, 2, 5, 2);
        colorLayout->setSpacing(5);
        
        QColor color;
        
        // Use hex color if available, otherwise fall back to parsing color name
        if (!filament.colorHex.isEmpty() && filament.colorHex != "#000000") {
            color = QColor(filament.colorHex);
        } else {
            // Legacy data: fall back to parsing the color name
            color = QColor(filament.color);
            if (!color.isValid()) {
                // Try some common color names
                QString lowerColor = filament.color.toLower();
                if (lowerColor == "black") color = QColor(0, 0, 0);
                else if (lowerColor == "white") color = QColor(255, 255, 255);
                else if (lowerColor == "red") color = QColor(255, 0, 0);
                else if (lowerColor == "green") color = QColor(0, 255, 0);
                else if (lowerColor == "blue") color = QColor(0, 0, 255);
                else if (lowerColor == "yellow") color = QColor(255, 255, 0);
                else if (lowerColor == "orange") color = QColor(255, 165, 0);
                else if (lowerColor == "purple") color = QColor(128, 0, 128);
                else if (lowerColor == "pink") color = QColor(255, 192, 203);
                else if (lowerColor == "gray" || lowerColor == "grey") color = QColor(128, 128, 128);
                else color = QColor(128, 128, 128); // Default gray
            }
        }
        
        QWidget *swatch = createColorSwatch(color, filament.color);
        colorLayout->addWidget(swatch);
        
        QLabel *colorLabel = new QLabel(filament.color);
        colorLayout->addWidget(colorLabel);
        colorLayout->addStretch();
        
        m_resultsTable->setCellWidget(row, 2, colorWidget);
        
        m_resultsTable->setItem(row, 3, new QTableWidgetItem(filament.filamentType));
        m_resultsTable->setItem(row, 4, new QTableWidgetItem(QString::number(filament.spoolCount)));
        
        QString weightText = filament.spoolWeight > 0 ? QString::number(filament.spoolWeight) + "g" : "";
        m_resultsTable->setItem(row, 5, new QTableWidgetItem(weightText));
        
        QString costText = filament.spoolCost > 0 ? QString("$%1").arg(filament.spoolCost, 0, 'f', 2) : "";
        m_resultsTable->setItem(row, 6, new QTableWidgetItem(costText));
        
        QString costPerGramText = "";
        if (filament.spoolWeight > 0 && filament.spoolCost > 0) {
            costPerGramText = QString("$%1").arg(filament.spoolCost / filament.spoolWeight, 0, 'f', 4);
        }
        m_resultsTable->setItem(row, 7, new QTableWidgetItem(costPerGramText));
        
        // Print settings columns
        QString nozzleText = filament.nozzleTemp > 0 ? QString::number(filament.nozzleTemp) + "°C" : "";
        m_resultsTable->setItem(row, 8, new QTableWidgetItem(nozzleText));
        
        QString bedText = filament.bedTemp > 0 ? QString::number(filament.bedTemp) + "°C" : "";
        m_resultsTable->setItem(row, 9, new QTableWidgetItem(bedText));
        
        QString speedText = filament.printSpeed > 0 ? QString::number(filament.printSpeed) + "mm/s" : "";
        m_resultsTable->setItem(row, 10, new QTableWidgetItem(speedText));
        
        QString layerText = filament.layerHeight > 0 ? QString::number(filament.layerHeight) + "mm" : "";
        m_resultsTable->setItem(row, 11, new QTableWidgetItem(layerText));
        
        m_resultsTable->setItem(row, 12, new QTableWidgetItem(filament.notes));
    }
    
    updateStatus();
}

QWidget *SearchDialog::createColorSwatch(const QColor &color, const QString &tooltip) const
{
    QWidget *swatch = new QWidget();
    swatch->setFixedSize(16, 16);
    swatch->setStyleSheet(QString("QWidget { background-color: %1; border: 1px solid #ccc; border-radius: 2px; }")
                         .arg(color.name()));
    swatch->setToolTip(tooltip.isEmpty() ? color.name() : tooltip);
    return swatch;
}

void SearchDialog::clearFilters()
{
    m_brandFilterCombo->setCurrentIndex(0);
    m_typeFilterCombo->setCurrentIndex(0);
    m_currencyFilterCombo->setCurrentIndex(0);
    m_minSpoolsSpinBox->setValue(0);
    m_maxSpoolsSpinBox->setValue(999);
    m_minWeightSpinBox->setValue(0.0);
    m_maxWeightSpinBox->setValue(99999.99);
    m_minCostSpinBox->setValue(0.0);
    m_maxCostSpinBox->setValue(99999.99);
    m_hasCostDataCheckBox->setChecked(false);
    m_hasPrintSettingsCheckBox->setChecked(false);
}

void SearchDialog::updateStatus()
{
    m_resultCountLabel->setText(QString("%1 result%2").arg(m_filteredFilaments.size()).arg(m_filteredFilaments.size() != 1 ? "s" : ""));
    
    if (m_filteredFilaments.isEmpty()) {
        m_statusLabel->setText("No results found");
    } else {
        m_statusLabel->setText(QString("Found %1 filament%2").arg(m_filteredFilaments.size()).arg(m_filteredFilaments.size() != 1 ? "s" : ""));
    }
}
