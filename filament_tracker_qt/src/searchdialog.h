#ifndef SEARCHDIALOG_H
#define SEARCHDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QPushButton>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QHeaderView>
#include <QLabel>
#include <QGroupBox>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QComboBox>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QCheckBox>
#include <QButtonGroup>
#include <QRadioButton>
#include <QProgressBar>
#include <QTimer>
#include <QFrame>
#include <QColor>

#include "database.h"

class SearchDialog : public QDialog
{
    Q_OBJECT

public:
    explicit SearchDialog(Database *database, QWidget *parent = nullptr);
    ~SearchDialog();

private slots:
    void onSearch();
    void onClear();
    void onExportResults();
    void onFilamentSelected(int row, int column);
    void onFilterChanged();
    void onSearchTextChanged(const QString &text);
    void performSearch();

private:
    void setupUI();
    void updateResults();
    void applyFilters();
    void clearFilters();
    void updateStatus();
    void populateFilterCombos();
    void doSearch();
    bool passesFilters(const Database::Filament &filament);
    QWidget *createColorSwatch(const QColor &color, const QString &tooltip = "") const;

    // Search controls
    QLineEdit *m_searchLineEdit;
    QPushButton *m_searchButton;
    QPushButton *m_clearButton;
    QPushButton *m_exportButton;
    QLabel *m_resultCountLabel;
    
    // Filter controls
    QGroupBox *m_filterGroup;
    QComboBox *m_brandFilterCombo;
    QComboBox *m_typeFilterCombo;
    QComboBox *m_currencyFilterCombo;
    QSpinBox *m_minSpoolsSpinBox;
    QSpinBox *m_maxSpoolsSpinBox;
    QDoubleSpinBox *m_minWeightSpinBox;
    QDoubleSpinBox *m_maxWeightSpinBox;
    QDoubleSpinBox *m_minCostSpinBox;
    QDoubleSpinBox *m_maxCostSpinBox;
    QCheckBox *m_hasCostDataCheckBox;
    QCheckBox *m_hasPrintSettingsCheckBox;
    
    // Results table
    QTableWidget *m_resultsTable;
    
    // Status
    QLabel *m_statusLabel;
    QProgressBar *m_progressBar;
    
    // Database
    Database *m_database;
    
    // Data
    QList<Database::Filament> m_allFilaments;
    QList<Database::Filament> m_filteredFilaments;
    QTimer *m_searchTimer;
    
    // Search state
    QString m_currentSearchText;
    bool m_isSearching;
};

#endif // SEARCHDIALOG_H
