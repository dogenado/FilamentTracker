#include "mainwindow.h"
#include <QApplication>
#include <QHeaderView>
#include <QKeySequence>
#include <QShortcut>
#include <QTimer>
#include <QDebug>
#include <QSqlQuery>
#include <QDialog>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , m_tabWidget(nullptr)
    , m_filamentsTable(nullptr)
    , m_searchLineEdit(nullptr)
    , m_searchButton(nullptr)
    , m_clearSearchButton(nullptr)
    , m_filamentCountLabel(nullptr)
    , m_brandLineEdit(nullptr)
    , m_colorLineEdit(nullptr)
    , m_typeComboBox(nullptr)
    , m_spoolCountSpinBox(nullptr)
    , m_weightSpinBox(nullptr)
    , m_costSpinBox(nullptr)
    , m_currencyComboBox(nullptr)
    , m_notesTextEdit(nullptr)
    , m_addButton(nullptr)
    , m_clearButton(nullptr)
    , m_totalValueLabel(nullptr)
    , m_totalWeightLabel(nullptr)
    , m_avgCostLabel(nullptr)
    , m_filamentCountLabel2(nullptr)
    , m_cheapestLabel(nullptr)
    , m_expensiveLabel(nullptr)
    , m_refreshAnalysisButton(nullptr)
    , m_totalSpoolsLabel(nullptr)
    , m_totalTypesLabel(nullptr)
    , m_totalBrandsLabel(nullptr)
    , m_typeTable(nullptr)
    , m_brandTable(nullptr)
    , m_refreshInventoryButton(nullptr)
    , m_addAction(nullptr)
    , m_editAction(nullptr)
    , m_deleteAction(nullptr)
    , m_refreshAction(nullptr)
    , m_searchAction(nullptr)
#ifdef HAVE_CHARTS
    , m_costAnalysisAction(nullptr)
#endif
    , m_inventoryAction(nullptr)
    , m_exportAction(nullptr)
    , m_importAction(nullptr)
    , m_aboutAction(nullptr)
    , m_addDialog(nullptr)
#ifdef HAVE_CHARTS
    , m_costDialog(nullptr)
#endif
    , m_searchDialog(nullptr)
    , m_database(nullptr)
    , m_dataLoaded(false)
{
    // Initialize database
    m_database = new Database(this);
    connect(m_database, &Database::databaseError, this, &MainWindow::onDatabaseError);
    connect(m_database, &Database::dataChanged, this, &MainWindow::onDataChanged);
    
    setupUI();
    setupMenuBar();
    setupToolBar();
    setupStatusBar();
    setupConnections();
    
    // Load initial data
    loadFilaments();
    
    // Set window properties
    setWindowTitle("🧵 Filament Tracker - 3D Printing Inventory Management");
    resize(1200, 800);
    setMinimumSize(800, 600);
}

MainWindow::~MainWindow()
{
    if (m_database) {
        m_database->close();
    }
}

void MainWindow::setupUI()
{
    // Central widget with tab widget
    m_tabWidget = new QTabWidget(this);
    setCentralWidget(m_tabWidget);
    
    // Create tabs
    createFilamentsTab();
    createAddFilamentTab();
#ifdef HAVE_CHARTS
    createCostAnalysisTab();
#endif
    createInventoryTab();
    createSearchTab();
}

void MainWindow::createFilamentsTab()
{
    QWidget *tab = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(tab);
    
    // Search and filter section
    QGroupBox *searchGroup = new QGroupBox("Search & Filter");
    QHBoxLayout *searchLayout = new QHBoxLayout(searchGroup);
    
    searchLayout->addWidget(new QLabel("Search:"));
    m_searchLineEdit = new QLineEdit();
    m_searchLineEdit->setPlaceholderText("Enter brand, color, or filament type...");
    searchLayout->addWidget(m_searchLineEdit);
    
    m_searchButton = new QPushButton("Search");
    searchLayout->addWidget(m_searchButton);
    
    m_clearSearchButton = new QPushButton("Clear");
    searchLayout->addWidget(m_clearSearchButton);
    
    searchLayout->addStretch();
    m_filamentCountLabel = new QLabel("0 filaments");
    searchLayout->addWidget(m_filamentCountLabel);
    
    layout->addWidget(searchGroup);
    
    // Filaments table
    m_filamentsTable = new QTableWidget();
    m_filamentsTable->setColumnCount(13);
    QStringList headers = {"ID", "Brand", "Color", "Type", "Spools", "Weight", "Cost", "Cost/g", "Nozzle", "Bed", "Speed", "Layer", "Actions"};
    m_filamentsTable->setHorizontalHeaderLabels(headers);
    
    // Configure table
    m_filamentsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_filamentsTable->setSelectionMode(QAbstractItemView::SingleSelection);
    m_filamentsTable->horizontalHeader()->setStretchLastSection(true);
    m_filamentsTable->verticalHeader()->setVisible(false);
    m_filamentsTable->setAlternatingRowColors(true);
    
    // Set column widths
    m_filamentsTable->setColumnWidth(0, 50);   // ID
    m_filamentsTable->setColumnWidth(1, 120);  // Brand
    m_filamentsTable->setColumnWidth(2, 100);  // Color
    m_filamentsTable->setColumnWidth(3, 70);   // Type
    m_filamentsTable->setColumnWidth(4, 60);   // Spools
    m_filamentsTable->setColumnWidth(5, 70);   // Weight
    m_filamentsTable->setColumnWidth(6, 70);   // Cost
    m_filamentsTable->setColumnWidth(7, 70);   // Cost/g
    m_filamentsTable->setColumnWidth(8, 70);   // Nozzle
    m_filamentsTable->setColumnWidth(9, 60);   // Bed
    m_filamentsTable->setColumnWidth(10, 70);  // Speed
    m_filamentsTable->setColumnWidth(11, 70);  // Layer
    m_filamentsTable->setColumnWidth(12, 120); // Actions
    
    layout->addWidget(m_filamentsTable);
    
    m_tabWidget->addTab(tab, "📦 Filaments");
}

void MainWindow::createAddFilamentTab()
{
    QWidget *tab = new QWidget();
    QScrollArea *scrollArea = new QScrollArea(tab);
    QWidget *scrollWidget = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(scrollWidget);
    
    // Basic Information Group
    QGroupBox *basicGroup = new QGroupBox("📦 Basic Information");
    QFormLayout *basicLayout = new QFormLayout(basicGroup);
    
    m_brandLineEdit = new QLineEdit();
    m_brandLineEdit->setPlaceholderText("e.g., Prusa, eSUN, Hatchbox");
    basicLayout->addRow("Brand:", m_brandLineEdit);
    
    m_colorLineEdit = new QLineEdit();
    m_colorLineEdit->setPlaceholderText("e.g., Galaxy Black, White, Clear");
    basicLayout->addRow("Color:", m_colorLineEdit);
    
    m_typeComboBox = new QComboBox();
    m_typeComboBox->addItems({"PLA", "ABS", "PETG", "TPU", "Nylon", "Wood", "Metal", "Carbon Fiber", "Other"});
    basicLayout->addRow("Type:", m_typeComboBox);
    
    m_spoolCountSpinBox = new QSpinBox();
    m_spoolCountSpinBox->setRange(0, 999);
    m_spoolCountSpinBox->setValue(1);
    basicLayout->addRow("Spool Count:", m_spoolCountSpinBox);
    
    layout->addWidget(basicGroup);
    
    // Cost Information Group
    QGroupBox *costGroup = new QGroupBox("💰 Cost Information");
    QFormLayout *costLayout = new QFormLayout(costGroup);
    
    m_weightSpinBox = new QDoubleSpinBox();
    m_weightSpinBox->setRange(0.0, 99999.99);
    m_weightSpinBox->setSuffix(" g");
    m_weightSpinBox->setDecimals(2);
    costLayout->addRow("Spool Weight:", m_weightSpinBox);
    
    m_costSpinBox = new QDoubleSpinBox();
    m_costSpinBox->setRange(0.0, 99999.99);
    m_costSpinBox->setSuffix(" $");
    m_costSpinBox->setDecimals(2);
    costLayout->addRow("Spool Cost:", m_costSpinBox);
    
    m_currencyComboBox = new QComboBox();
    m_currencyComboBox->addItems({"USD", "EUR", "GBP", "CAD", "AUD", "JPY"});
    costLayout->addRow("Currency:", m_currencyComboBox);
    
    layout->addWidget(costGroup);
    
    // Notes Group
    QGroupBox *notesGroup = new QGroupBox("📝 Notes");
    QVBoxLayout *notesLayout = new QVBoxLayout(notesGroup);
    
    m_notesTextEdit = new QTextEdit();
    m_notesTextEdit->setPlaceholderText("Additional notes about this filament...");
    m_notesTextEdit->setMaximumHeight(100);
    notesLayout->addWidget(m_notesTextEdit);
    
    layout->addWidget(notesGroup);
    
    // Buttons
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addStretch();
    
    m_addButton = new QPushButton("💾 Add Filament");
    m_addButton->setDefault(true);
    buttonLayout->addWidget(m_addButton);
    
    m_clearButton = new QPushButton("🗑️ Clear Form");
    buttonLayout->addWidget(m_clearButton);
    
    layout->addLayout(buttonLayout);
    layout->addStretch();
    
    scrollArea->setWidget(scrollWidget);
    scrollArea->setWidgetResizable(true);
    
    QVBoxLayout *tabLayout = new QVBoxLayout(tab);
    tabLayout->addWidget(scrollArea);
    
    m_tabWidget->addTab(tab, "➕ Add Filament");
}

#ifdef HAVE_CHARTS
void MainWindow::createCostAnalysisTab()
{
    QWidget *tab = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(tab);
    
    // Statistics section
    QGroupBox *statsGroup = new QGroupBox("📊 Statistics");
    QGridLayout *statsLayout = new QGridLayout(statsGroup);
    
    statsLayout->addWidget(new QLabel("Total Value:"), 0, 0);
    m_totalValueLabel = new QLabel("$0.00");
    m_totalValueLabel->setStyleSheet("font-weight: bold; font-size: 14px;");
    statsLayout->addWidget(m_totalValueLabel, 0, 1);
    
    statsLayout->addWidget(new QLabel("Total Weight:"), 0, 2);
    m_totalWeightLabel = new QLabel("0g");
    m_totalWeightLabel->setStyleSheet("font-weight: bold; font-size: 14px;");
    statsLayout->addWidget(m_totalWeightLabel, 0, 3);
    
    statsLayout->addWidget(new QLabel("Average Cost/g:"), 1, 0);
    m_avgCostLabel = new QLabel("$0.0000/g");
    m_avgCostLabel->setStyleSheet("font-weight: bold; font-size: 14px;");
    statsLayout->addWidget(m_avgCostLabel, 1, 1);
    
    statsLayout->addWidget(new QLabel("Filaments with Cost Data:"), 1, 2);
    m_filamentCountLabel2 = new QLabel("0");
    m_filamentCountLabel2->setStyleSheet("font-weight: bold; font-size: 14px;");
    statsLayout->addWidget(m_filamentCountLabel2, 1, 3);
    
    layout->addWidget(statsGroup);
    
    // Best value comparison
    QGroupBox *comparisonGroup = new QGroupBox("🏆 Best Value");
    QHBoxLayout *comparisonLayout = new QHBoxLayout(comparisonGroup);
    
    QWidget *cheapestWidget = new QWidget();
    QVBoxLayout *cheapestLayout = new QVBoxLayout(cheapestWidget);
    QLabel *cheapestTitle = new QLabel("💚 Cheapest");
    cheapestTitle->setStyleSheet("color: green; font-weight: bold;");
    cheapestLayout->addWidget(cheapestTitle);
    m_cheapestLabel = new QLabel("N/A");
    cheapestLayout->addWidget(m_cheapestLabel);
    
    QWidget *expensiveWidget = new QWidget();
    QVBoxLayout *expensiveLayout = new QVBoxLayout(expensiveWidget);
    QLabel *expensiveTitle = new QLabel("💸 Most Expensive");
    expensiveTitle->setStyleSheet("color: red; font-weight: bold;");
    expensiveLayout->addWidget(expensiveTitle);
    m_expensiveLabel = new QLabel("N/A");
    expensiveLayout->addWidget(m_expensiveLabel);
    
    comparisonLayout->addWidget(cheapestWidget);
    comparisonLayout->addWidget(expensiveWidget);
    
    layout->addWidget(comparisonGroup);
    
    // Refresh button
    m_refreshAnalysisButton = new QPushButton("🔄 Refresh Analysis");
    layout->addWidget(m_refreshAnalysisButton);
    
    layout->addStretch();
    
    m_tabWidget->addTab(tab, "💰 Cost Analysis");
}
#endif

void MainWindow::createInventoryTab()
{
    QWidget *tab = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(tab);
    
    // Summary section
    QGroupBox *summaryGroup = new QGroupBox("📊 Summary");
    QGridLayout *summaryLayout = new QGridLayout(summaryGroup);
    
    summaryLayout->addWidget(new QLabel("Total Spools:"), 0, 0);
    m_totalSpoolsLabel = new QLabel("0");
    m_totalSpoolsLabel->setStyleSheet("font-weight: bold; font-size: 14px;");
    summaryLayout->addWidget(m_totalSpoolsLabel, 0, 1);
    
    summaryLayout->addWidget(new QLabel("Filament Types:"), 0, 2);
    m_totalTypesLabel = new QLabel("0");
    m_totalTypesLabel->setStyleSheet("font-weight: bold; font-size: 14px;");
    summaryLayout->addWidget(m_totalTypesLabel, 0, 3);
    
    summaryLayout->addWidget(new QLabel("Brands:"), 1, 0);
    m_totalBrandsLabel = new QLabel("0");
    m_totalBrandsLabel->setStyleSheet("font-weight: bold; font-size: 14px;");
    summaryLayout->addWidget(m_totalBrandsLabel, 1, 1);
    
    layout->addWidget(summaryGroup);
    
    // Details section with tables
    QSplitter *splitter = new QSplitter(Qt::Horizontal);
    
    // By Type table
    QGroupBox *typeGroup = new QGroupBox("📋 By Filament Type");
    QVBoxLayout *typeLayout = new QVBoxLayout(typeGroup);
    
    m_typeTable = new QTableWidget();
    m_typeTable->setColumnCount(2);
    m_typeTable->setHorizontalHeaderLabels({"Type", "Spools"});
    m_typeTable->horizontalHeader()->setStretchLastSection(true);
    m_typeTable->verticalHeader()->setVisible(false);
    typeLayout->addWidget(m_typeTable);
    
    // By Brand table
    QGroupBox *brandGroup = new QGroupBox("🏭 By Brand");
    QVBoxLayout *brandLayout = new QVBoxLayout(brandGroup);
    
    m_brandTable = new QTableWidget();
    m_brandTable->setColumnCount(2);
    m_brandTable->setHorizontalHeaderLabels({"Brand", "Spools"});
    m_brandTable->horizontalHeader()->setStretchLastSection(true);
    m_brandTable->verticalHeader()->setVisible(false);
    brandLayout->addWidget(m_brandTable);
    
    splitter->addWidget(typeGroup);
    splitter->addWidget(brandGroup);
    splitter->setSizes({300, 300});
    
    layout->addWidget(splitter);
    
    // Refresh button
    m_refreshInventoryButton = new QPushButton("🔄 Refresh Summary");
    layout->addWidget(m_refreshInventoryButton);
    
    m_tabWidget->addTab(tab, "📊 Inventory");
}

void MainWindow::createSearchTab()
{
    QWidget *tab = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(tab);
    
    // Search section
    QGroupBox *searchGroup = new QGroupBox("🔍 Search Filaments");
    QHBoxLayout *searchLayout = new QHBoxLayout(searchGroup);
    
    searchLayout->addWidget(new QLabel("Search:"));
    QLineEdit *searchLineEdit = new QLineEdit();
    searchLineEdit->setPlaceholderText("Enter search term...");
    searchLayout->addWidget(searchLineEdit);
    
    QPushButton *searchButton = new QPushButton("Search");
    searchLayout->addWidget(searchButton);
    
    QPushButton *clearButton = new QPushButton("Clear");
    searchLayout->addWidget(clearButton);
    
    layout->addWidget(searchGroup);
    
    // Results table
    QTableWidget *resultsTable = new QTableWidget();
    resultsTable->setColumnCount(12);
    QStringList headers = {"ID", "Brand", "Color", "Type", "Spools", "Weight", "Cost", "Cost/g", "Nozzle", "Bed", "Speed", "Layer"};
    resultsTable->setHorizontalHeaderLabels(headers);
    resultsTable->horizontalHeader()->setStretchLastSection(true);
    resultsTable->verticalHeader()->setVisible(false);
    resultsTable->setAlternatingRowColors(true);
    
    layout->addWidget(resultsTable);
    
    m_tabWidget->addTab(tab, "🔍 Search");
}

void MainWindow::setupMenuBar()
{
    QMenuBar *menuBar = this->menuBar();
    
    // File menu
    QMenu *fileMenu = menuBar->addMenu("&File");
    
    m_exportAction = new QAction("&Export Data", this);
    m_exportAction->setShortcut(QKeySequence::Save);
    fileMenu->addAction(m_exportAction);
    
    m_importAction = new QAction("&Import Data", this);
    m_importAction->setShortcut(QKeySequence::Open);
    fileMenu->addAction(m_importAction);
    
    fileMenu->addSeparator();
    
    QAction *exitAction = new QAction("E&xit", this);
    exitAction->setShortcut(QKeySequence::Quit);
    connect(exitAction, &QAction::triggered, this, &QMainWindow::close);
    fileMenu->addAction(exitAction);
    
    // Edit menu
    QMenu *editMenu = menuBar->addMenu("&Edit");
    
    m_addAction = new QAction("&Add Filament", this);
    m_addAction->setShortcut(QKeySequence::New);
    editMenu->addAction(m_addAction);
    
    m_editAction = new QAction("&Edit Filament", this);
    m_editAction->setShortcut(QKeySequence(Qt::Key_E, Qt::ControlModifier));
    editMenu->addAction(m_editAction);
    
    m_deleteAction = new QAction("&Delete Filament", this);
    m_deleteAction->setShortcut(QKeySequence::Delete);
    editMenu->addAction(m_deleteAction);
    
    editMenu->addSeparator();
    
    m_refreshAction = new QAction("&Refresh", this);
    m_refreshAction->setShortcut(QKeySequence::Refresh);
    editMenu->addAction(m_refreshAction);
    
    // View menu
    QMenu *viewMenu = menuBar->addMenu("&View");
    
    m_searchAction = new QAction("&Search", this);
    m_searchAction->setShortcut(QKeySequence::Find);
    viewMenu->addAction(m_searchAction);
    
#ifdef HAVE_CHARTS
    m_costAnalysisAction = new QAction("&Cost Analysis", this);
    viewMenu->addAction(m_costAnalysisAction);
#endif
    
    m_inventoryAction = new QAction("&Inventory Summary", this);
    viewMenu->addAction(m_inventoryAction);
    
    // Help menu
    QMenu *helpMenu = menuBar->addMenu("&Help");
    
    m_aboutAction = new QAction("&About", this);
    helpMenu->addAction(m_aboutAction);
}

void MainWindow::setupToolBar()
{
    QToolBar *toolBar = addToolBar("Main");
    toolBar->setMovable(false);
    
    toolBar->addAction(m_addAction);
    toolBar->addAction(m_editAction);
    toolBar->addAction(m_deleteAction);
    toolBar->addSeparator();
    toolBar->addAction(m_refreshAction);
    toolBar->addAction(m_searchAction);
#ifdef HAVE_CHARTS
    toolBar->addAction(m_costAnalysisAction);
#endif
    toolBar->addAction(m_inventoryAction);
}

void MainWindow::setupStatusBar()
{
    QStatusBar *statusBar = this->statusBar();
    
    // Add permanent widgets on the left
    QLabel *databaseLabel = new QLabel("Database: filaments.db");
    databaseLabel->setStyleSheet("color: #666; font-size: 11px;");
    statusBar->addPermanentWidget(databaseLabel);
    
    // Add spacer
    QWidget *spacer = new QWidget();
    spacer->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    statusBar->addWidget(spacer);
    
    // Add connection status on the right
    QLabel *connectionLabel = new QLabel("🟢 Connected");
    connectionLabel->setStyleSheet("color: #4CAF50; font-size: 11px;");
    statusBar->addPermanentWidget(connectionLabel);
    
    statusBar->showMessage("Ready");
}

void MainWindow::setupConnections()
{
    // Button connections
    connect(m_searchButton, &QPushButton::clicked, this, &MainWindow::onSearchFilaments);
    connect(m_clearSearchButton, &QPushButton::clicked, this, &MainWindow::onRefreshData);
    connect(m_addButton, &QPushButton::clicked, this, &MainWindow::onAddFilament);
    connect(m_clearButton, &QPushButton::clicked, this, &MainWindow::clearAddForm);
#ifdef HAVE_CHARTS
    connect(m_refreshAnalysisButton, &QPushButton::clicked, this, &MainWindow::onCostAnalysis);
#endif
    connect(m_refreshInventoryButton, &QPushButton::clicked, this, &MainWindow::onInventorySummary);
    
    // Menu and toolbar connections
    connect(m_addAction, &QAction::triggered, this, &MainWindow::onAddFilament);
    connect(m_editAction, &QAction::triggered, this, &MainWindow::onEditFilament);
    connect(m_deleteAction, &QAction::triggered, this, [this]() { onDeleteFilament(); });
    connect(m_refreshAction, &QAction::triggered, this, &MainWindow::onRefreshData);
    connect(m_searchAction, &QAction::triggered, this, &MainWindow::onSearchFilaments);
#ifdef HAVE_CHARTS
    connect(m_costAnalysisAction, &QAction::triggered, this, &MainWindow::onCostAnalysis);
#endif
    connect(m_inventoryAction, &QAction::triggered, this, &MainWindow::onInventorySummary);
    connect(m_exportAction, &QAction::triggered, this, &MainWindow::onExportData);
    connect(m_importAction, &QAction::triggered, this, &MainWindow::onImportData);
    connect(m_aboutAction, &QAction::triggered, this, &MainWindow::onAbout);
    
    // Table connections
    connect(m_filamentsTable, &QTableWidget::itemSelectionChanged, this, &MainWindow::onFilamentSelectionChanged);
    connect(m_filamentsTable, &QTableWidget::itemDoubleClicked, this, &MainWindow::onEditFilament);
    
    // Search connections
    connect(m_searchLineEdit, &QLineEdit::returnPressed, this, &MainWindow::onSearchFilaments);
    
    // Keyboard shortcuts
    new QShortcut(QKeySequence::Delete, this, SLOT(onDeleteFilament()));
    new QShortcut(QKeySequence::Refresh, this, SLOT(onRefreshData()));
}

void MainWindow::loadFilaments()
{
    if (!m_database->initialize()) {
        showError("Failed to initialize database");
        return;
    }
    
    m_filaments = m_database->getAllFilaments();
    m_dataLoaded = true;
    
    refreshDisplay();
    updateActionStates();
}

void MainWindow::refreshDisplay()
{
    if (!m_dataLoaded) {
        return;
    }
    
    // Update filaments table
    m_filamentsTable->setRowCount(m_filaments.size());
    
    for (int row = 0; row < m_filaments.size(); ++row) {
        const Database::Filament &filament = m_filaments[row];
        
        m_filamentsTable->setItem(row, 0, new QTableWidgetItem(QString::number(filament.id)));
        m_filamentsTable->setItem(row, 1, new QTableWidgetItem(filament.brand));
        
        // Color column with swatch
        QWidget *colorWidget = new QWidget();
        QHBoxLayout *colorLayout = new QHBoxLayout(colorWidget);
        colorLayout->setContentsMargins(5, 2, 5, 2);
        colorLayout->setSpacing(5);
        
        QColor color;
        if (!filament.colorHex.isEmpty()) {
            color = QColor(filament.colorHex);
        } else {
            // Legacy data: fall back to parsing the color name
            color = parseColor(filament.color);
        }
        QWidget *swatch = createColorSwatch(color, filament.color);
        colorLayout->addWidget(swatch);
        
        QLabel *colorLabel = new QLabel(filament.color);
        // Remove explicit color styling to match other columns
        colorLayout->addWidget(colorLabel);
        colorLayout->addStretch();
        
        m_filamentsTable->setCellWidget(row, 2, colorWidget);
        
        m_filamentsTable->setItem(row, 3, new QTableWidgetItem(filament.filamentType));
        m_filamentsTable->setItem(row, 4, new QTableWidgetItem(QString::number(filament.spoolCount)));
        
        QString weightText = filament.spoolWeight > 0 ? QString::number(filament.spoolWeight) + "g" : "";
        m_filamentsTable->setItem(row, 5, new QTableWidgetItem(weightText));
        
        QString costText = filament.spoolCost > 0 ? QString("$%1").arg(filament.spoolCost, 0, 'f', 2) : "";
        m_filamentsTable->setItem(row, 6, new QTableWidgetItem(costText));
        
        QString costPerGramText = "";
        if (filament.spoolWeight > 0 && filament.spoolCost > 0) {
            costPerGramText = QString("$%1").arg(filament.spoolCost / filament.spoolWeight, 0, 'f', 4);
        }
        m_filamentsTable->setItem(row, 7, new QTableWidgetItem(costPerGramText));
        
        // Print settings columns
        QString nozzleText = filament.nozzleTemp > 0 ? QString::number(filament.nozzleTemp) + "°C" : "";
        m_filamentsTable->setItem(row, 8, new QTableWidgetItem(nozzleText));
        
        QString bedText = filament.bedTemp > 0 ? QString::number(filament.bedTemp) + "°C" : "";
        m_filamentsTable->setItem(row, 9, new QTableWidgetItem(bedText));
        
        QString speedText = filament.printSpeed > 0 ? QString::number(filament.printSpeed) + "mm/s" : "";
        m_filamentsTable->setItem(row, 10, new QTableWidgetItem(speedText));
        
        QString layerText = filament.layerHeight > 0 ? QString::number(filament.layerHeight) + "mm" : "";
        m_filamentsTable->setItem(row, 11, new QTableWidgetItem(layerText));
        
        // Actions column with edit/delete buttons
        QWidget *actionsWidget = new QWidget();
        QHBoxLayout *actionsLayout = new QHBoxLayout(actionsWidget);
        actionsLayout->setContentsMargins(5, 2, 5, 2);
        
        QPushButton *editButton = new QPushButton("✏️");
        editButton->setMaximumSize(30, 25);
        connect(editButton, &QPushButton::clicked, [this, filament]() {
            // Get the row for this filament and select it
            for (int i = 0; i < m_filaments.size(); ++i) {
                if (m_filaments[i].id == filament.id) {
                    m_filamentsTable->selectRow(i);
                    break;
                }
            }
            onEditFilament();
        });
        
        QPushButton *deleteButton = new QPushButton("🗑️");
        deleteButton->setMaximumSize(30, 25);
        connect(deleteButton, &QPushButton::clicked, [this, filament]() {
            onDeleteFilament(filament.id);
        });
        
        actionsLayout->addWidget(editButton);
        actionsLayout->addWidget(deleteButton);
        actionsLayout->addStretch();
        
        m_filamentsTable->setCellWidget(row, 12, actionsWidget);
    }
    
    // Update count label
    m_filamentCountLabel->setText(QString("%1 filament%2").arg(m_filaments.size()).arg(m_filaments.size() != 1 ? "s" : ""));
    
    // Update other displays
#ifdef HAVE_CHARTS
    updateCostAnalysis();
#endif
    updateInventorySummary();
}

#ifdef HAVE_CHARTS
void MainWindow::updateCostAnalysis()
{
    m_costAnalysis = m_database->getCostAnalysis();
    
    m_totalValueLabel->setText(QString("$%1").arg(m_costAnalysis.totalValue, 0, 'f', 2));
    m_totalWeightLabel->setText(QString("%1g").arg(m_costAnalysis.totalWeight, 0, 'f', 0));
    m_avgCostLabel->setText(QString("$%1/g").arg(m_costAnalysis.averageCostPerGram, 0, 'f', 4));
    m_filamentCountLabel2->setText(QString::number(m_costAnalysis.filamentsWithCosts));
    
    if (m_costAnalysis.filamentsWithCosts > 0) {
        m_cheapestLabel->setText(QString("%1 %2 (%3) - $%4/g")
                                .arg(m_costAnalysis.cheapestFilament.brand)
                                .arg(m_costAnalysis.cheapestFilament.color)
                                .arg(m_costAnalysis.cheapestFilament.filamentType)
                                .arg(m_costAnalysis.cheapestFilament.spoolCost / m_costAnalysis.cheapestFilament.spoolWeight, 0, 'f', 4));
        
        m_expensiveLabel->setText(QString("%1 %2 (%3) - $%4/g")
                                 .arg(m_costAnalysis.mostExpensiveFilament.brand)
                                 .arg(m_costAnalysis.mostExpensiveFilament.color)
                                 .arg(m_costAnalysis.mostExpensiveFilament.filamentType)
                                 .arg(m_costAnalysis.mostExpensiveFilament.spoolCost / m_costAnalysis.mostExpensiveFilament.spoolWeight, 0, 'f', 4));
    } else {
        m_cheapestLabel->setText("N/A");
        m_expensiveLabel->setText("N/A");
    }
}
#endif

void MainWindow::updateInventorySummary()
{
    m_inventorySummary = m_database->getInventorySummary();
    
    m_totalSpoolsLabel->setText(QString::number(m_inventorySummary.totalSpools));
    m_totalTypesLabel->setText(QString::number(m_inventorySummary.totalTypes));
    m_totalBrandsLabel->setText(QString::number(m_inventorySummary.totalBrands));
    
    // Update type table
    m_typeTable->setRowCount(m_inventorySummary.byType.size());
    int row = 0;
    for (auto it = m_inventorySummary.byType.begin(); it != m_inventorySummary.byType.end(); ++it) {
        m_typeTable->setItem(row, 0, new QTableWidgetItem(it.key()));
        m_typeTable->setItem(row, 1, new QTableWidgetItem(QString::number(it.value())));
        row++;
    }
    
    // Update brand table
    m_brandTable->setRowCount(m_inventorySummary.byBrand.size());
    row = 0;
    for (auto it = m_inventorySummary.byBrand.begin(); it != m_inventorySummary.byBrand.end(); ++it) {
        m_brandTable->setItem(row, 0, new QTableWidgetItem(it.key()));
        m_brandTable->setItem(row, 1, new QTableWidgetItem(QString::number(it.value())));
        row++;
    }
}

void MainWindow::updateActionStates()
{
    bool hasSelection = m_filamentsTable->currentRow() >= 0;
    bool hasData = !m_filaments.isEmpty();
    
    m_editAction->setEnabled(hasSelection);
    m_deleteAction->setEnabled(hasSelection);
    m_searchAction->setEnabled(hasData);
#ifdef HAVE_CHARTS
    m_costAnalysisAction->setEnabled(hasData);
#endif
    m_inventoryAction->setEnabled(hasData);
}

void MainWindow::onAddFilament()
{
    AddFilamentDialog *addDialog = new AddFilamentDialog(m_database, this);
    
    addDialog->setWindowTitle("Add Filament");
    Database::Filament emptyFilament;
    emptyFilament.id = 0; // New filament
    addDialog->setFilament(emptyFilament); // Clear form for new filament
    
    if (addDialog->exec() == QDialog::Accepted) {
        Database::Filament filament = addDialog->getFilament();
        
        if (m_database->addFilament(filament)) {
            // Add print settings if any are specified
            if (filament.nozzleTemp > 0 || filament.bedTemp > 0 || filament.printSpeed > 0 ||
                filament.layerHeight > 0.0 || filament.infillPercentage > 0 || 
                filament.extrusionMultiplier != 1.0 || filament.scalingX != 1.0 || 
                filament.scalingY != 1.0 || filament.scalingZ != 1.0 || 
                filament.retractionDistance > 0.0 || filament.retractionSpeed > 0 ||
                !filament.settingsNotes.isEmpty()) {
                
                m_database->addPrintSettings(filament.id, filament);
            }
            
            showInfo("Filament added successfully!");
            loadFilaments(); // Refresh data
        } else {
            showError("Failed to add filament");
        }
    }
    
    delete addDialog;
}

void MainWindow::clearAddForm()
{
    m_brandLineEdit->clear();
    m_colorLineEdit->clear();
    m_typeComboBox->setCurrentIndex(0);
    m_spoolCountSpinBox->setValue(1);
    m_weightSpinBox->setValue(0.0);
    m_costSpinBox->setValue(0.0);
    m_currencyComboBox->setCurrentIndex(0);
    m_notesTextEdit->clear();
}

void MainWindow::onEditFilament()
{
    int currentRow = m_filamentsTable->currentRow();
    if (currentRow < 0 || currentRow >= m_filaments.size()) {
        showError("Please select a filament to edit");
        return;
    }
    
    AddFilamentDialog *editDialog = new AddFilamentDialog(m_database, this);
    
    const Database::Filament &filament = m_filaments[currentRow];
    editDialog->setWindowTitle("Edit Filament");
    editDialog->setFilament(filament);
    
    if (editDialog->exec() == QDialog::Accepted) {
        Database::Filament updatedFilament = editDialog->getFilament();
        updatedFilament.id = filament.id; // Keep the original ID
        
        if (m_database->updateFilament(updatedFilament)) {
            // Update print settings if any are specified
            m_database->updatePrintSettings(filament.id, updatedFilament);
            
            showInfo("Filament updated successfully!");
            loadFilaments(); // Refresh data
        } else {
            showError("Failed to update filament");
        }
    }
    
    delete editDialog;
}

void MainWindow::onDeleteFilament()
{
    int currentRow = m_filamentsTable->currentRow();
    if (currentRow < 0 || currentRow >= m_filaments.size()) {
        showError("Please select a filament to delete");
        return;
    }
    
    const Database::Filament &filament = m_filaments[currentRow];
    
    QMessageBox::StandardButton reply = QMessageBox::question(this, "Confirm Delete",
        QString("Are you sure you want to delete '%1 %2 (%3)'?\n\nThis will also delete all associated print settings.")
        .arg(filament.brand).arg(filament.color).arg(filament.filamentType),
        QMessageBox::Yes | QMessageBox::No);
    
    if (reply == QMessageBox::Yes) {
        if (m_database->deleteFilament(filament.id)) {
            showInfo("Filament deleted successfully!");
            loadFilaments(); // Refresh data
        } else {
            showError("Failed to delete filament");
        }
    }
}

void MainWindow::onDeleteFilament(int filamentId)
{
    QMessageBox::StandardButton reply = QMessageBox::question(this, "Confirm Delete",
        "Are you sure you want to delete this filament?\n\nThis will also delete all associated print settings.",
        QMessageBox::Yes | QMessageBox::No);
    
    if (reply == QMessageBox::Yes) {
        if (m_database->deleteFilament(filamentId)) {
            showInfo("Filament deleted successfully!");
            loadFilaments(); // Refresh data
        } else {
            showError("Failed to delete filament");
        }
    }
}

void MainWindow::onRefreshData()
{
    loadFilaments();
    statusBar()->showMessage("Data refreshed", 2000);
}

void MainWindow::onSearchFilaments()
{
    QString searchTerm = m_searchLineEdit->text().trimmed();
    if (searchTerm.isEmpty()) {
        loadFilaments(); // Show all filaments
        return;
    }
    
    m_filaments = m_database->searchFilaments(searchTerm);
    refreshDisplay();
    
    statusBar()->showMessage(QString("Found %1 result(s)").arg(m_filaments.size()), 3000);
}

#ifdef HAVE_CHARTS
void MainWindow::onCostAnalysis()
{
    updateCostAnalysis();
    m_tabWidget->setCurrentIndex(2); // Switch to cost analysis tab
}
#endif

void MainWindow::onInventorySummary()
{
    updateInventorySummary();
    m_tabWidget->setCurrentIndex(3); // Switch to inventory tab
}

void MainWindow::onExportData()
{
    QString filename = QFileDialog::getSaveFileName(this, "Export Data", 
        QString("filament_export_%1.json").arg(QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss")),
        "JSON Files (*.json)");
    
    if (!filename.isEmpty()) {
        QString jsonData = m_database->exportData();
        
        QFile file(filename);
        if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QTextStream out(&file);
            out << jsonData;
            file.close();
            showInfo("Data exported successfully!");
        } else {
            showError("Failed to export data");
        }
    }
}

void MainWindow::onImportData()
{
    QString filename = QFileDialog::getOpenFileName(this, "Import Data", "", 
        "JSON Files (*.json)");
    
    if (!filename.isEmpty()) {
        QFile file(filename);
        if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            QTextStream in(&file);
            QString jsonData = in.readAll();
            file.close();
            
            if (m_database->importData(jsonData)) {
                showInfo("Data imported successfully!");
                loadFilaments(); // Refresh data
            } else {
                showError("Failed to import data");
            }
        } else {
            showError("Failed to open file");
        }
    }
}

void MainWindow::onAbout()
{
    QMessageBox::about(this, "About Filament Tracker",
        "<h3>🧵 Filament Tracker</h3>"
        "<p>A native desktop application for managing 3D printing filament inventory.</p>"
        "<p><b>Version:</b> 1.0.0</p>"
        "<p><b>License:</b> Unlicense (Public Domain)</p>"
        "<p><b>Features:</b></p>"
        "<ul>"
        "<li>Filament inventory management</li>"
        "<li>Print settings tracking</li>"
        "<li>Cost analysis and comparisons</li>"
        "<li>Data export/import</li>"
        "<li>Search and organization</li>"
        "</ul>");
}

void MainWindow::onFilamentSelectionChanged()
{
    updateActionStates();
}

void MainWindow::onDatabaseError(const QString &error)
{
    showError("Database Error: " + error);
}

void MainWindow::onDataChanged()
{
    // Refresh data when database changes
    QTimer::singleShot(100, this, &MainWindow::loadFilaments);
}

void MainWindow::updateStatusBar()
{
    statusBar()->showMessage(QString("Database: %1 | %2 filament%3")
        .arg(m_database->databasePath())
        .arg(m_filaments.size())
        .arg(m_filaments.size() != 1 ? "s" : ""), 3000);
}

void MainWindow::showError(const QString &message)
{
    QMessageBox::critical(this, "Error", message);
    statusBar()->showMessage("Error: " + message, 5000);
}

void MainWindow::showInfo(const QString &message)
{
    QMessageBox::information(this, "Information", message);
    statusBar()->showMessage(message, 3000);
}

QColor MainWindow::parseColor(const QString &colorText) const
{
    QString trimmed = colorText.trimmed();
    
    // Try to parse as hex color first
    QColor color(trimmed);
    if (color.isValid()) {
        return color;
    }
    
    // Try some common color names
    if (trimmed.toLower() == "black") return QColor(0, 0, 0);
    if (trimmed.toLower() == "white") return QColor(255, 255, 255);
    if (trimmed.toLower() == "red") return QColor(255, 0, 0);
    if (trimmed.toLower() == "green") return QColor(0, 255, 0);
    if (trimmed.toLower() == "blue") return QColor(0, 0, 255);
    if (trimmed.toLower() == "yellow") return QColor(255, 255, 0);
    if (trimmed.toLower() == "orange") return QColor(255, 165, 0);
    if (trimmed.toLower() == "purple") return QColor(128, 0, 128);
    if (trimmed.toLower() == "pink") return QColor(255, 192, 203);
    if (trimmed.toLower() == "gray" || trimmed.toLower() == "grey") return QColor(128, 128, 128);
    if (trimmed.toLower() == "brown") return QColor(165, 42, 42);
    if (trimmed.toLower() == "silver") return QColor(192, 192, 192);
    if (trimmed.toLower() == "gold") return QColor(255, 215, 0);
    if (trimmed.toLower() == "clear" || trimmed.toLower() == "transparent") return QColor(200, 200, 200, 100);
    
    // Default to light gray if no valid color found
    return QColor(220, 220, 220);
}

QWidget *MainWindow::createColorSwatch(const QColor &color, const QString &tooltip) const
{
    QWidget *swatch = new QWidget();
    swatch->setFixedSize(20, 20);
    swatch->setStyleSheet(QString("QWidget { background-color: %1; border: 1px solid #ccc; border-radius: 2px; }")
                         .arg(color.name()));
    swatch->setToolTip(tooltip.isEmpty() ? color.name() : tooltip);
    return swatch;
}
