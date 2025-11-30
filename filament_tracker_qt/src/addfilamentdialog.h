#ifndef ADDFILAMENTDIALOG_H
#define ADDFILAMENTDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QComboBox>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QTextEdit>
#include <QPushButton>
#include <QGroupBox>
#include <QFormLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QDialogButtonBox>
#include <QLabel>
#include <QFrame>
#include <QColorDialog>
#include <QToolButton>
#include <QColor>
#include <QPalette>
#include <QDebug>

#include "database.h"

class AddFilamentDialog : public QDialog
{
    Q_OBJECT

public:
    explicit AddFilamentDialog(Database *database, QWidget *parent = nullptr);
    ~AddFilamentDialog();

    Database::Filament getFilament() const { return m_filament; }
    void setFilament(const Database::Filament &filament);

private slots:
    void onAccepted();
    void onRejected();
    void validateInput();
    void onColorPickerClicked();
    void onTypeComboBoxChanged();
    void onInheritSettingsClicked();

private:
    void setupUI();
    void clearForm();
    bool validateForm();
    void updateColorPreview(const QColor &color);
    QColor getCurrentColor() const;
    QColor guessColorFromName(const QString &colorName) const;
    void populateInheritSettingsComboBox();
    void inheritSettingsFromFilament(int filamentId);
    QColor m_storedColor; // Store the actual selected color

    // Form fields
    QLineEdit *m_brandLineEdit;
    QLineEdit *m_colorLineEdit;
    QToolButton *m_colorPickerButton;
    QFrame *m_colorPreviewLabel;
    QComboBox *m_typeComboBox;
    QLineEdit *m_otherTypeLineEdit;
    QComboBox *m_inheritSettingsComboBox;
    QPushButton *m_inheritSettingsButton;
    QSpinBox *m_spoolCountSpinBox;
    QDoubleSpinBox *m_weightSpinBox;
    QDoubleSpinBox *m_costSpinBox;
    QComboBox *m_currencyComboBox;
    QTextEdit *m_notesTextEdit;
    
    // Print settings fields
    QSpinBox *m_nozzleTempSpinBox;
    QSpinBox *m_bedTempSpinBox;
    QSpinBox *m_printSpeedSpinBox;
    QDoubleSpinBox *m_layerHeightSpinBox;
    QSpinBox *m_infillSpinBox;
    QDoubleSpinBox *m_extrusionMultiplierSpinBox;
    QDoubleSpinBox *m_scalingXSpinBox;
    QDoubleSpinBox *m_scalingYSpinBox;
    QDoubleSpinBox *m_scalingZSpinBox;
    QDoubleSpinBox *m_retractionDistanceSpinBox;
    QSpinBox *m_retractionSpeedSpinBox;
    QTextEdit *m_settingsNotesTextEdit;
    
    // Buttons
    QPushButton *m_addButton;
    QPushButton *m_clearButton;
    QPushButton *m_cancelButton;
    
    // Database
    Database *m_database;
    
    // Data
    Database::Filament m_filament;
    bool m_isEditMode;
};

#endif // ADDFILAMENTDIALOG_H