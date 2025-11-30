#include "addfilamentdialog.h"
#include <QMessageBox>
#include <QTabWidget>
#include <QScrollArea>

AddFilamentDialog::AddFilamentDialog(Database *database, QWidget *parent)
    : QDialog(parent)
    , m_brandLineEdit(nullptr)
    , m_colorLineEdit(nullptr)
    , m_colorPickerButton(nullptr)
    , m_colorPreviewLabel(nullptr)
    , m_typeComboBox(nullptr)
    , m_otherTypeLineEdit(nullptr)
    , m_inheritSettingsComboBox(nullptr)
    , m_inheritSettingsButton(nullptr)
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
    , m_storedColor(128, 128, 128) // Default gray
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
    
    // Color input with picker - create inline layout
    QHBoxLayout *colorRowLayout = new QHBoxLayout();
    
    m_colorLineEdit = new QLineEdit();
    m_colorLineEdit->setPlaceholderText("e.g., Galaxy Black, White, Clear");
    m_colorLineEdit->setStyleSheet("QLineEdit { padding: 5px; }");
    
    m_colorPickerButton = new QToolButton();
    m_colorPickerButton->setText("🎨");
    m_colorPickerButton->setToolTip("Choose color");
    m_colorPickerButton->setFixedSize(30, 30);
    m_colorPickerButton->setStyleSheet("QToolButton { padding: 2px; font-size: 14px; border: 1px solid #ccc; border-radius: 3px; }");
    
    m_colorPreviewLabel = new QFrame();
    m_colorPreviewLabel->setFixedSize(24, 24);
    m_colorPreviewLabel->setStyleSheet("QFrame { border: 1px solid #ccc; border-radius: 2px; }");
    m_colorPreviewLabel->setAutoFillBackground(true);
    updateColorPreview(QColor(128, 128, 128)); // Default gray
    
    colorRowLayout->addWidget(m_colorLineEdit, 1);
    colorRowLayout->addWidget(m_colorPreviewLabel);
    colorRowLayout->addWidget(m_colorPickerButton);
    colorRowLayout->setSpacing(5);
    
    basicLayout->addRow("Color *:", colorRowLayout);
    
    m_typeComboBox = new QComboBox();
    m_typeComboBox->addItems({"PLA", "ABS", "PETG", "TPU", "Nylon", "ASA", "PC", "PET", "Other"});
    basicLayout->addRow("Type *:", m_typeComboBox);
    
    // Create "Other" type text input (initially hidden)
    m_otherTypeLineEdit = new QLineEdit();
    m_otherTypeLineEdit->setPlaceholderText("Enter custom filament type...");
    m_otherTypeLineEdit->setVisible(false);
    basicLayout->addRow("", m_otherTypeLineEdit);
    
    m_spoolCountSpinBox = new QSpinBox();
    m_spoolCountSpinBox->setRange(0, 999);
    m_spoolCountSpinBox->setValue(1);
    basicLayout->addRow("Spool Count:", m_spoolCountSpinBox);
    
    // Inherit settings section
    QGroupBox *inheritGroup = new QGroupBox("📋 Inherit Settings (Optional)");
    QVBoxLayout *inheritLayout = new QVBoxLayout(inheritGroup);
    
    QHBoxLayout *inheritComboLayout = new QHBoxLayout();
    m_inheritSettingsComboBox = new QComboBox();
    m_inheritSettingsComboBox->setPlaceholderText("Select filament to inherit settings from...");
    populateInheritSettingsComboBox();
    inheritComboLayout->addWidget(m_inheritSettingsComboBox);
    
    m_inheritSettingsButton = new QPushButton("📥 Inherit Settings");
    m_inheritSettingsButton->setEnabled(false);
    inheritComboLayout->addWidget(m_inheritSettingsButton);
    
    inheritLayout->addLayout(inheritComboLayout);
    
    QLabel *inheritHelpLabel = new QLabel("Copy print settings from an existing filament (useful for same brand, different colors)");
    inheritHelpLabel->setStyleSheet("font-size: 11px; color: #666;");
    inheritHelpLabel->setWordWrap(true);
    inheritLayout->addWidget(inheritHelpLabel);
    
    basicLayout->addRow(inheritGroup);
    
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
    m_extrusionMultiplierSpinBox->setDecimals(3);
    m_extrusionMultiplierSpinBox->setSingleStep(0.001);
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
    connect(m_colorPickerButton, &QPushButton::clicked, this, &AddFilamentDialog::onColorPickerClicked);
    connect(m_typeComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &AddFilamentDialog::onTypeComboBoxChanged);
    connect(m_inheritSettingsComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this](int index) {
        m_inheritSettingsButton->setEnabled(index > 0);
    });
    connect(m_inheritSettingsButton, &QPushButton::clicked, this, &AddFilamentDialog::onInheritSettingsClicked);
    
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
    
    // Load the stored hex color if available, otherwise fall back to parsing
    if (!filament.colorHex.isEmpty()) {
        m_storedColor = QColor(filament.colorHex);
    } else {
        // Legacy data: try to parse color from the stored data, but don't override descriptive names
        QColor parsedColor = QColor(filament.color);
        if (parsedColor.isValid() && (filament.color.startsWith("#") || filament.color.length() <= 10)) {
            // It's likely a hex code or simple color name
            m_storedColor = parsedColor;
        } else {
            // It's a descriptive name, try to guess a reasonable color or use default
            m_storedColor = guessColorFromName(filament.color);
        }
    }
    updateColorPreview(m_storedColor);
    
    // Set filament type - handle custom types
    int typeIndex = m_typeComboBox->findText(filament.filamentType);
    if (typeIndex >= 0) {
        m_typeComboBox->setCurrentIndex(typeIndex);
        m_otherTypeLineEdit->setVisible(false);
    } else {
        // Custom type not in dropdown
        m_typeComboBox->setCurrentText("Other");
        m_otherTypeLineEdit->setText(filament.filamentType);
        m_otherTypeLineEdit->setVisible(true);
    }
    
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
    m_filament.colorHex = m_storedColor.name();
    
    // Handle filament type selection
    if (m_typeComboBox->currentText() == "Other") {
        m_filament.filamentType = m_otherTypeLineEdit->text().trimmed();
        if (m_filament.filamentType.isEmpty()) {
            QMessageBox::warning(this, "Validation Error", "Please enter a custom filament type or select a different type.");
            m_otherTypeLineEdit->setFocus();
            return;
        }
    } else {
        m_filament.filamentType = m_typeComboBox->currentText();
    }
    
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
    
    // Additional validation for "Other" type
    if (m_typeComboBox->currentText() == "Other") {
        isValid = isValid && !m_otherTypeLineEdit->text().trimmed().isEmpty();
    }
    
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
    
    if (m_typeComboBox->currentText() == "Other" && m_otherTypeLineEdit->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Validation Error", "Custom filament type is required when 'Other' is selected");
        m_otherTypeLineEdit->setFocus();
        return false;
    }
    
    return true;
}

void AddFilamentDialog::clearForm()
{
    m_brandLineEdit->clear();
    m_colorLineEdit->clear();
    m_storedColor = QColor(128, 128, 128); // Reset to default gray
    updateColorPreview(m_storedColor);
    m_typeComboBox->setCurrentIndex(0);
    m_otherTypeLineEdit->clear();
    m_otherTypeLineEdit->setVisible(false);
    m_spoolCountSpinBox->setValue(1);
    
    // Clear inherit settings
    m_inheritSettingsComboBox->setCurrentIndex(0);
    m_inheritSettingsButton->setEnabled(false);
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

void AddFilamentDialog::onColorPickerClicked()
{
    QColor color = QColorDialog::getColor(m_storedColor, this, "Choose Filament Color");
    
    if (color.isValid()) {
        // Store the selected color independently
        m_storedColor = color;
        
        // Update the color preview with the stored color
        updateColorPreview(m_storedColor);
        
        // Only update text field if it's empty or contains a hex code
        // Don't override descriptive color names like "Bloody Murder"
        QString currentText = m_colorLineEdit->text().trimmed();
        if (currentText.isEmpty() || 
            currentText.startsWith("#") || 
            currentText.toLower() == "white" ||
            currentText.toLower() == "black" ||
            currentText.toLower() == "clear" ||
            currentText.toLower() == "transparent") {
            m_colorLineEdit->setText(color.name());
        }
    }
}

void AddFilamentDialog::onTypeComboBoxChanged()
{
    // Show/hide the "Other" text input based on selection
    bool isOther = (m_typeComboBox->currentText() == "Other");
    m_otherTypeLineEdit->setVisible(isOther);
    if (isOther) {
        m_otherTypeLineEdit->setFocus();
    }
    validateInput();
}

void AddFilamentDialog::updateColorPreview(const QColor &color)
{
    QString style = QString("QFrame { border: 1px solid #ccc; border-radius: 3px; background-color: %1; }")
                     .arg(color.name());
    m_colorPreviewLabel->setStyleSheet(style);
    m_colorPreviewLabel->update(); // Force immediate repaint
}

QColor AddFilamentDialog::getCurrentColor() const
{
    QString colorText = m_colorLineEdit->text().trimmed();
    
    // Try to parse as hex color first
    QColor color(colorText);
    if (color.isValid()) {
        return color;
    }
    
    // Try some common color names
    if (colorText.toLower() == "black") return QColor(0, 0, 0);
    if (colorText.toLower() == "white") return QColor(255, 255, 255);
    if (colorText.toLower() == "red") return QColor(255, 0, 0);
    if (colorText.toLower() == "green") return QColor(0, 255, 0);
    if (colorText.toLower() == "blue") return QColor(0, 0, 255);
    if (colorText.toLower() == "yellow") return QColor(255, 255, 0);
    if (colorText.toLower() == "orange") return QColor(255, 165, 0);
    if (colorText.toLower() == "purple") return QColor(128, 0, 128);
    if (colorText.toLower() == "pink") return QColor(255, 192, 203);
    if (colorText.toLower() == "gray" || colorText.toLower() == "grey") return QColor(128, 128, 128);
    if (colorText.toLower() == "clear" || colorText.toLower() == "transparent") return QColor(0, 0, 0, 0);
    
    // Default to gray if no valid color found
    return QColor(128, 128, 128);
}

void AddFilamentDialog::populateInheritSettingsComboBox()
{
    m_inheritSettingsComboBox->clear();
    m_inheritSettingsComboBox->addItem("Select filament to inherit from...", -1);
    
    QList<Database::Filament> filaments = m_database->getAllFilaments();
    for (const Database::Filament &filament : filaments) {
        QString displayText = QString("%1 - %2 %3 (%4)")
            .arg(filament.brand)
            .arg(filament.color)
            .arg(filament.filamentType)
            .arg(filament.id);
        m_inheritSettingsComboBox->addItem(displayText, filament.id);
    }
}

void AddFilamentDialog::onInheritSettingsClicked()
{
    int currentIndex = m_inheritSettingsComboBox->currentIndex();
    if (currentIndex <= 0) {
        return; // No valid selection
    }
    
    int filamentId = m_inheritSettingsComboBox->currentData().toInt();
    if (filamentId > 0) {
        inheritSettingsFromFilament(filamentId);
    }
}

void AddFilamentDialog::inheritSettingsFromFilament(int filamentId)
{
    Database::Filament sourceFilament = m_database->getFilamentById(filamentId);
    
    if (sourceFilament.id <= 0) {
        QMessageBox::warning(this, "Error", "Could not load filament settings.");
        return;
    }
    
    // Debug: Print what we're inheriting
    qDebug() << "Inheriting from filament ID:" << filamentId;
    qDebug() << "Source nozzle temp:" << sourceFilament.nozzleTemp;
    qDebug() << "Source bed temp:" << sourceFilament.bedTemp;
    qDebug() << "Source print speed:" << sourceFilament.printSpeed;
    
    // Inherit print settings (only if values are actually set)
    if (sourceFilament.nozzleTemp > 0) {
        m_nozzleTempSpinBox->setValue(sourceFilament.nozzleTemp);
    }
    if (sourceFilament.bedTemp > 0) {
        m_bedTempSpinBox->setValue(sourceFilament.bedTemp);
    }
    if (sourceFilament.printSpeed > 0) {
        m_printSpeedSpinBox->setValue(sourceFilament.printSpeed);
    }
    if (sourceFilament.layerHeight > 0.0) {
        m_layerHeightSpinBox->setValue(sourceFilament.layerHeight);
    }
    if (sourceFilament.infillPercentage > 0) {
        m_infillSpinBox->setValue(sourceFilament.infillPercentage);
    }
    if (sourceFilament.extrusionMultiplier > 0.0) {
        m_extrusionMultiplierSpinBox->setValue(sourceFilament.extrusionMultiplier);
    }
    if (sourceFilament.scalingX > 0.0) {
        m_scalingXSpinBox->setValue(sourceFilament.scalingX);
    }
    if (sourceFilament.scalingY > 0.0) {
        m_scalingYSpinBox->setValue(sourceFilament.scalingY);
    }
    if (sourceFilament.scalingZ > 0.0) {
        m_scalingZSpinBox->setValue(sourceFilament.scalingZ);
    }
    if (sourceFilament.retractionDistance > 0.0) {
        m_retractionDistanceSpinBox->setValue(sourceFilament.retractionDistance);
    }
    if (sourceFilament.retractionSpeed > 0) {
        m_retractionSpeedSpinBox->setValue(sourceFilament.retractionSpeed);
    }
    if (!sourceFilament.settingsNotes.isEmpty()) {
        m_settingsNotesTextEdit->setPlainText(sourceFilament.settingsNotes);
    }
    
    // Debug: Verify values were set
    qDebug() << "Set nozzle temp to:" << m_nozzleTempSpinBox->value();
    qDebug() << "Set bed temp to:" << m_bedTempSpinBox->value();
    qDebug() << "Set print speed to:" << m_printSpeedSpinBox->value();
    
    // Also inherit cost information (but don't override user input)
    if (m_weightSpinBox->value() == 0.0 && sourceFilament.spoolWeight > 0) {
        m_weightSpinBox->setValue(sourceFilament.spoolWeight);
    }
    
    if (m_costSpinBox->value() == 0.0 && sourceFilament.spoolCost > 0) {
        m_costSpinBox->setValue(sourceFilament.spoolCost);
    }
    
    if (m_currencyComboBox->currentText() == "USD" && !sourceFilament.currency.isEmpty()) {
        m_currencyComboBox->setCurrentText(sourceFilament.currency);
    }
    
    // Also inherit basic info that might be useful (but don't override user input)
    if (m_brandLineEdit->text().isEmpty()) {
        m_brandLineEdit->setText(sourceFilament.brand);
    }
    
    if (m_typeComboBox->currentText() == "PLA" && m_typeComboBox->findText(sourceFilament.filamentType) >= 0) {
        m_typeComboBox->setCurrentText(sourceFilament.filamentType);
    }
    
    // Show success message
    QMessageBox::information(this, "Settings Inherited", 
        QString("Print settings have been inherited from:\n%1 - %2 %3")
        .arg(sourceFilament.brand)
        .arg(sourceFilament.color)
        .arg(sourceFilament.filamentType));
}

QColor AddFilamentDialog::guessColorFromName(const QString &colorName) const
{
    QString lowerName = colorName.toLower();
    
    // Try to extract color hints from descriptive names
    if (lowerName.contains("red") || lowerName.contains("blood") || lowerName.contains("crimson") || lowerName.contains("ruby")) {
        return QColor(200, 50, 50); // Dark red
    }
    if (lowerName.contains("orange") || lowerName.contains("ambrosia") || lowerName.contains("sunset") || lowerName.contains("fire")) {
        return QColor(255, 140, 0); // Dark orange
    }
    if (lowerName.contains("yellow") || lowerName.contains("gold") || lowerName.contains("sun") || lowerName.contains("lemon")) {
        return QColor(255, 215, 0); // Gold
    }
    if (lowerName.contains("green") || lowerName.contains("forest") || lowerName.contains("emerald") || lowerName.contains("lime")) {
        return QColor(34, 139, 34); // Forest green
    }
    if (lowerName.contains("blue") || lowerName.contains("ocean") || lowerName.contains("sky") || lowerName.contains("navy")) {
        return QColor(70, 130, 180); // Steel blue
    }
    if (lowerName.contains("purple") || lowerName.contains("violet") || lowerName.contains("lavender") || lowerName.contains("amethyst")) {
        return QColor(147, 112, 219); // Medium purple
    }
    if (lowerName.contains("pink") || lowerName.contains("rose") || lowerName.contains("magenta") || lowerName.contains("fuchsia")) {
        return QColor(255, 182, 193); // Light pink
    }
    if (lowerName.contains("black") || lowerName.contains("dark") || lowerName.contains("midnight") || lowerName.contains("shadow")) {
        return QColor(50, 50, 50); // Dark gray
    }
    if (lowerName.contains("white") || lowerName.contains("snow") || lowerName.contains("ivory") || lowerName.contains("pearl")) {
        return QColor(245, 245, 245); // Off-white
    }
    if (lowerName.contains("gray") || lowerName.contains("grey") || lowerName.contains("silver") || lowerName.contains("stone")) {
        return QColor(128, 128, 128); // Gray
    }
    if (lowerName.contains("brown") || lowerName.contains("coffee") || lowerName.contains("chocolate") || lowerName.contains("bronze")) {
        return QColor(139, 69, 19); // Saddle brown
    }
    if (lowerName.contains("clear") || lowerName.contains("transparent") || lowerName.contains("crystal")) {
        return QColor(200, 200, 200, 100); // Semi-transparent light gray
    }
    
    // Default to gray if no color hints found
    return QColor(128, 128, 128);
}