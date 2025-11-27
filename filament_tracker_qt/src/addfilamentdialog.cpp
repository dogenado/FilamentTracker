#include "addfilamentdialog.h"
#include <QMessageBox>
#include <QTabWidget>
#include <QScrollArea>

AddFilamentDialog::AddFilamentDialog(Database *database, QWidget *parent)
    : QDialog(parent)
    , m_brandLineEdit(nullptr)
    , m_colorLineEdit(nullptr)
    , m_typeComboBox(nullptr)
    , m_spoolCountSpinBox(nullptr)
    , m_weightSpinBox(nullptr)
    , m_costSpinBox(nullptr)
    , m_currencyComboBox(nullptr)
    , m_notesTextEdit(nullptr)
    , m_nozzleTempSpinBox(nullptr)
    , m_bedTempSpinBox(nullptr)
    , m_printSpeedSpinBox(nullptr)
    , m_layerHeightSpinBox(nullptr)
    , m_infillSpinBox(nullptr)
    , m_extrusionMultiplierSpinBox(nullptr)
    , m_scalingXSpinBox(nullptr)
    , m_scalingYSpinBox(nullptr)
    , m_scalingZSpinBox(nullptr)
    , m_retractionDistanceSpinBox(nullptr)
    , m_retractionSpeedSpinBox(nullptr)
    , m_settingsNotesTextEdit(nullptr)
    , m_addButton(nullptr)
    , m_clearButton(nullptr)
    , m_cancelButton(nullptr)
    , m_database(database)
    , m_isEditMode(false)
{
    setWindowTitle("Add Filament");
    setModal(true);
    resize(600, 700);
    
    setupUI();
}

AddFilamentDialog::~AddFilamentDialog()
{
}

void AddFilamentDialog::setupUI()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    
    // Create tab widget for organized sections
    QTabWidget *tabWidget = new QTabWidget();
    
    // Basic Information Tab
    QWidget *basicTab = new QWidget();
    QFormLayout *basicLayout = new QFormLayout(basicTab);
    
    m_brandLineEdit = new QLineEdit();
    m_brandLineEdit->setPlaceholderText("e.g., Prusa, eSUN, Hatchbox");
    basicLayout->addRow("Brand *:", m_brandLineEdit);
    
    m_colorLineEdit = new QLineEdit();
    m_colorLineEdit->setPlaceholderText("e.g., Galaxy Black, White, Clear");
    basicLayout->addRow("Color *:", m_colorLineEdit);
    
    m_typeComboBox = new QComboBox();
    m_typeComboBox->addItems({"PLA", "ABS", "PETG", "TPU", "Nylon", "Wood", "Metal", "Carbon Fiber", "Other"});
    basicLayout->addRow("Type *:", m_typeComboBox);
    
    m_spoolCountSpinBox = new QSpinBox();
    m_spoolCountSpinBox->setRange(0, 999);
    m_spoolCountSpinBox->setValue(1);
    basicLayout->addRow("Spool Count:", m_spoolCountSpinBox);
    
    m_notesTextEdit = new QTextEdit();
    m_notesTextEdit->setPlaceholderText("Additional notes about this filament...");
    m_notesTextEdit->setMaximumHeight(80);
    basicLayout->addRow("Notes:", m_notesTextEdit);
    
    tabWidget->addTab(basicTab, "📦 Basic Info");
    
    // Cost Information Tab
    QWidget *costTab = new QWidget();
    QFormLayout *costLayout = new QFormLayout(costTab);
    
    m_weightSpinBox = new QDoubleSpinBox();
    m_weightSpinBox->setRange(0.0, 99999.99);
    m_weightSpinBox->setSuffix(" g");
    m_weightSpinBox->setDecimals(2);
    m_weightSpinBox->setSpecialValueText("Not specified");
    costLayout->addRow("Spool Weight:", m_weightSpinBox);
    
    m_costSpinBox = new QDoubleSpinBox();
    m_costSpinBox->setRange(0.0, 99999.99);
    m_costSpinBox->setSuffix(" $");
    m_costSpinBox->setDecimals(2);
    m_costSpinBox->setSpecialValueText("Not specified");
    costLayout->addRow("Spool Cost:", m_costSpinBox);
    
    m_currencyComboBox = new QComboBox();
    m_currencyComboBox->addItems({"USD", "EUR", "GBP", "CAD", "AUD", "JPY"});
    costLayout->addRow("Currency:", m_currencyComboBox);
    
    tabWidget->addTab(costTab, "💰 Cost Info");
    
    // Print Settings Tab
    QWidget *settingsTab = new QWidget();
    QScrollArea *scrollArea = new QScrollArea(settingsTab);
    QWidget *scrollWidget = new QWidget();
    QVBoxLayout *settingsLayout = new QVBoxLayout(scrollWidget);
    
    // Temperature Settings
    QGroupBox *tempGroup = new QGroupBox("🌡️ Temperature Settings");
    QFormLayout *tempLayout = new QFormLayout(tempGroup);
    
    m_nozzleTempSpinBox = new QSpinBox();
    m_nozzleTempSpinBox->setRange(0, 500);
    m_nozzleTempSpinBox->setSuffix(" °C");
    m_nozzleTempSpinBox->setSpecialValueText("Not set");
    tempLayout->addRow("Nozzle Temperature:", m_nozzleTempSpinBox);
    
    m_bedTempSpinBox = new QSpinBox();
    m_bedTempSpinBox->setRange(0, 200);
    m_bedTempSpinBox->setSuffix(" °C");
    m_bedTempSpinBox->setSpecialValueText("Not set");
    tempLayout->addRow("Bed Temperature:", m_bedTempSpinBox);
    
    settingsLayout->addWidget(tempGroup);
    
    // Print Parameters
    QGroupBox *paramGroup = new QGroupBox("⚡ Print Parameters");
    QFormLayout *paramLayout = new QFormLayout(paramGroup);
    
    m_printSpeedSpinBox = new QSpinBox();
    m_printSpeedSpinBox->setRange(0, 500);
    m_printSpeedSpinBox->setSuffix(" mm/s");
    m_printSpeedSpinBox->setSpecialValueText("Not set");
    paramLayout->addRow("Print Speed:", m_printSpeedSpinBox);
    
    m_layerHeightSpinBox = new QDoubleSpinBox();
    m_layerHeightSpinBox->setRange(0.0, 1.0);
    m_layerHeightSpinBox->setSuffix(" mm");
    m_layerHeightSpinBox->setDecimals(3);
    m_layerHeightSpinBox->setSingleStep(0.01);
    m_layerHeightSpinBox->setSpecialValueText("Not set");
    paramLayout->addRow("Layer Height:", m_layerHeightSpinBox);
    
    m_infillSpinBox = new QSpinBox();
    m_infillSpinBox->setRange(0, 100);
    m_infillSpinBox->setSuffix(" %");
    m_infillSpinBox->setSpecialValueText("Not set");
    paramLayout->addRow("Infill Percentage:", m_infillSpinBox);
    
    m_extrusionMultiplierSpinBox = new QDoubleSpinBox();
    m_extrusionMultiplierSpinBox->setRange(0.1, 2.0);
    m_extrusionMultiplierSpinBox->setDecimals(2);
    m_extrusionMultiplierSpinBox->setSingleStep(0.01);
    m_extrusionMultiplierSpinBox->setValue(1.0);
    paramLayout->addRow("Extrusion Multiplier:", m_extrusionMultiplierSpinBox);
    
    settingsLayout->addWidget(paramGroup);
    
    // Scaling Factors
    QGroupBox *scaleGroup = new QGroupBox("📏 Scaling Factors");
    QFormLayout *scaleLayout = new QFormLayout(scaleGroup);
    
    m_scalingXSpinBox = new QDoubleSpinBox();
    m_scalingXSpinBox->setRange(0.1, 2.0);
    m_scalingXSpinBox->setDecimals(3);
    m_scalingXSpinBox->setSingleStep(0.001);
    m_scalingXSpinBox->setValue(1.0);
    scaleLayout->addRow("X-axis Scaling:", m_scalingXSpinBox);
    
    m_scalingYSpinBox = new QDoubleSpinBox();
    m_scalingYSpinBox->setRange(0.1, 2.0);
    m_scalingYSpinBox->setDecimals(3);
    m_scalingYSpinBox->setSingleStep(0.001);
    m_scalingYSpinBox->setValue(1.0);
    scaleLayout->addRow("Y-axis Scaling:", m_scalingYSpinBox);
    
    m_scalingZSpinBox = new QDoubleSpinBox();
    m_scalingZSpinBox->setRange(0.1, 2.0);
    m_scalingZSpinBox->setDecimals(3);
    m_scalingZSpinBox->setSingleStep(0.001);
    m_scalingZSpinBox->setValue(1.0);
    scaleLayout->addRow("Z-axis Scaling:", m_scalingZSpinBox);
    
    settingsLayout->addWidget(scaleGroup);
    
    // Retraction Settings
    QGroupBox *retractGroup = new QGroupBox("↩️ Retraction Settings");
    QFormLayout *retractLayout = new QFormLayout(retractGroup);
    
    m_retractionDistanceSpinBox = new QDoubleSpinBox();
    m_retractionDistanceSpinBox->setRange(0.0, 20.0);
    m_retractionDistanceSpinBox->setSuffix(" mm");
    m_retractionDistanceSpinBox->setDecimals(1);
    m_retractionDistanceSpinBox->setSingleStep(0.1);
    m_retractionDistanceSpinBox->setSpecialValueText("Not set");
    retractLayout->addRow("Retraction Distance:", m_retractionDistanceSpinBox);
    
    m_retractionSpeedSpinBox = new QSpinBox();
    m_retractionSpeedSpinBox->setRange(0, 200);
    m_retractionSpeedSpinBox->setSuffix(" mm/s");
    m_retractionSpeedSpinBox->setSpecialValueText("Not set");
    retractLayout->addRow("Retraction Speed:", m_retractionSpeedSpinBox);
    
    settingsLayout->addWidget(retractGroup);
    
    // Settings Notes
    QGroupBox *settingsNotesGroup = new QGroupBox("📝 Settings Notes");
    QVBoxLayout *settingsNotesLayout = new QVBoxLayout(settingsNotesGroup);
    
    m_settingsNotesTextEdit = new QTextEdit();
    m_settingsNotesTextEdit->setPlaceholderText("Notes about these print settings...");
    m_settingsNotesTextEdit->setMaximumHeight(60);
    settingsNotesLayout->addWidget(m_settingsNotesTextEdit);
    
    settingsLayout->addWidget(settingsNotesGroup);
    settingsLayout->addStretch();
    
    scrollArea->setWidget(scrollWidget);
    scrollArea->setWidgetResizable(true);
    
    QVBoxLayout *settingsTabLayout = new QVBoxLayout(settingsTab);
    settingsTabLayout->addWidget(scrollArea);
    
    tabWidget->addTab(settingsTab, "⚙️ Print Settings");
    
    mainLayout->addWidget(tabWidget);
    
    // Button box
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addStretch();
    
    m_addButton = new QPushButton("💾 Add Filament");
    m_addButton->setDefault(true);
    buttonLayout->addWidget(m_addButton);
    
    m_clearButton = new QPushButton("🗑️ Clear Form");
    buttonLayout->addWidget(m_clearButton);
    
    m_cancelButton = new QPushButton("❌ Cancel");
    buttonLayout->addWidget(m_cancelButton);
    
    mainLayout->addLayout(buttonLayout);
    
    // Connect signals
    connect(m_addButton, &QPushButton::clicked, this, &AddFilamentDialog::onAccepted);
    connect(m_clearButton, &QPushButton::clicked, this, &AddFilamentDialog::clearForm);
    connect(m_cancelButton, &QPushButton::clicked, this, &AddFilamentDialog::onRejected);
    
    // Validate input as user types
    connect(m_brandLineEdit, &QLineEdit::textChanged, this, &AddFilamentDialog::validateInput);
    connect(m_colorLineEdit, &QLineEdit::textChanged, this, &AddFilamentDialog::validateInput);
}

void AddFilamentDialog::setFilament(const Database::Filament &filament)
{
    m_filament = filament;
    m_isEditMode = true;
    
    setWindowTitle("Edit Filament");
    m_addButton->setText("💾 Update Filament");
    
    // Populate form fields
    m_brandLineEdit->setText(filament.brand);
    m_colorLineEdit->setText(filament.color);
    m_typeComboBox->setCurrentText(filament.filamentType);
    m_spoolCountSpinBox->setValue(filament.spoolCount);
    m_weightSpinBox->setValue(filament.spoolWeight);
    m_costSpinBox->setValue(filament.spoolCost);
    m_currencyComboBox->setCurrentText(filament.currency);
    m_notesTextEdit->setPlainText(filament.notes);
    
    // Print settings
    m_nozzleTempSpinBox->setValue(filament.nozzleTemp);
    m_bedTempSpinBox->setValue(filament.bedTemp);
    m_printSpeedSpinBox->setValue(filament.printSpeed);
    m_layerHeightSpinBox->setValue(filament.layerHeight);
    m_infillSpinBox->setValue(filament.infillPercentage);
    m_extrusionMultiplierSpinBox->setValue(filament.extrusionMultiplier);
    m_scalingXSpinBox->setValue(filament.scalingX);
    m_scalingYSpinBox->setValue(filament.scalingY);
    m_scalingZSpinBox->setValue(filament.scalingZ);
    m_retractionDistanceSpinBox->setValue(filament.retractionDistance);
    m_retractionSpeedSpinBox->setValue(filament.retractionSpeed);
    m_settingsNotesTextEdit->setPlainText(filament.settingsNotes);
}

void AddFilamentDialog::onAccepted()
{
    if (!validateForm()) {
        return;
    }
    
    // Populate filament data
    m_filament.brand = m_brandLineEdit->text().trimmed();
    m_filament.color = m_colorLineEdit->text().trimmed();
    m_filament.filamentType = m_typeComboBox->currentText();
    m_filament.spoolCount = m_spoolCountSpinBox->value();
    m_filament.spoolWeight = m_weightSpinBox->value();
    m_filament.spoolCost = m_costSpinBox->value();
    m_filament.currency = m_currencyComboBox->currentText();
    m_filament.notes = m_notesTextEdit->toPlainText().trimmed();
    
    // Print settings
    m_filament.nozzleTemp = m_nozzleTempSpinBox->value();
    m_filament.bedTemp = m_bedTempSpinBox->value();
    m_filament.printSpeed = m_printSpeedSpinBox->value();
    m_filament.layerHeight = m_layerHeightSpinBox->value();
    m_filament.infillPercentage = m_infillSpinBox->value();
    m_filament.extrusionMultiplier = m_extrusionMultiplierSpinBox->value();
    m_filament.scalingX = m_scalingXSpinBox->value();
    m_filament.scalingY = m_scalingYSpinBox->value();
    m_filament.scalingZ = m_scalingZSpinBox->value();
    m_filament.retractionDistance = m_retractionDistanceSpinBox->value();
    m_filament.retractionSpeed = m_retractionSpeedSpinBox->value();
    m_filament.settingsNotes = m_settingsNotesTextEdit->toPlainText().trimmed();
    
    accept();
}

void AddFilamentDialog::onRejected()
{
    reject();
}

void AddFilamentDialog::validateInput()
{
    bool isValid = !m_brandLineEdit->text().trimmed().isEmpty() && 
                   !m_colorLineEdit->text().trimmed().isEmpty();
    
    m_addButton->setEnabled(isValid);
}

bool AddFilamentDialog::validateForm()
{
    if (m_brandLineEdit->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Validation Error", "Brand is required");
        m_brandLineEdit->setFocus();
        return false;
    }
    
    if (m_colorLineEdit->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Validation Error", "Color is required");
        m_colorLineEdit->setFocus();
        return false;
    }
    
    if (m_typeComboBox->currentText().isEmpty()) {
        QMessageBox::warning(this, "Validation Error", "Filament type is required");
        m_typeComboBox->setFocus();
        return false;
    }
    
    return true;
}

void AddFilamentDialog::clearForm()
{
    m_brandLineEdit->clear();
    m_colorLineEdit->clear();
    m_typeComboBox->setCurrentIndex(0);
    m_spoolCountSpinBox->setValue(1);
    m_weightSpinBox->setValue(0.0);
    m_costSpinBox->setValue(0.0);
    m_currencyComboBox->setCurrentIndex(0);
    m_notesTextEdit->clear();
    
    // Clear print settings
    m_nozzleTempSpinBox->setValue(0);
    m_bedTempSpinBox->setValue(0);
    m_printSpeedSpinBox->setValue(0);
    m_layerHeightSpinBox->setValue(0.0);
    m_infillSpinBox->setValue(0);
    m_extrusionMultiplierSpinBox->setValue(1.0);
    m_scalingXSpinBox->setValue(1.0);
    m_scalingYSpinBox->setValue(1.0);
    m_scalingZSpinBox->setValue(1.0);
    m_retractionDistanceSpinBox->setValue(0.0);
    m_retractionSpeedSpinBox->setValue(0);
    m_settingsNotesTextEdit->clear();
}
