#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QPushButton>
#include <QLineEdit>
#include <QLabel>
#include <QTabWidget>
#include <QStatusBar>
#include <QMenuBar>
#include <QToolBar>
#include <QAction>
#include <QProgressBar>
#include <QComboBox>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QTextEdit>
#include <QGroupBox>
#include <QGridLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QMessageBox>
#include <QFileDialog>
#include <QInputDialog>
#include <QSortFilterProxyModel>
#include <QStandardItemModel>
#include <QHeaderView>
#include <QScrollArea>
#include <QSplitter>
#include <QDialog>
#include <QApplication>
#include <QDateTime>
#include <QFile>
#include <QTextStream>

#include "database.h"
#include "addfilamentdialog.h"
#ifdef HAVE_CHARTS
#include "costanalysisdialog.h"
#endif
#include "searchdialog.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onAddFilament();
    void onEditFilament();
    void onDeleteFilament();
    void onRefreshData();
    void onSearchFilaments();
#ifdef HAVE_CHARTS
    void onCostAnalysis();
#endif
    void onInventorySummary();
    void onExportData();
    void onImportData();
    void onAbout();
    
    void onFilamentSelectionChanged();
    void onDatabaseError(const QString &error);
    void onDataChanged();
    
    void updateStatusBar();
    void updateActionStates();

private:
    void setupUI();
    void setupMenuBar();
    void setupToolBar();
    void setupStatusBar();
    void setupConnections();
    
    void loadFilaments();
    void refreshDisplay();
    
    // Tab creation methods
    void createFilamentsTab();
    void createAddFilamentTab();
#ifdef HAVE_CHARTS
    void createCostAnalysisTab();
#endif
    void createInventoryTab();
    void createSearchTab();
    
    // Update methods
#ifdef HAVE_CHARTS
    void updateCostAnalysis();
#endif
    void updateInventorySummary();
    void clearAddForm();
    
    // Overloaded delete method
    void onDeleteFilament(int filamentId);
    
    void showError(const QString &message);
    void showInfo(const QString &message);
    
    // Color utilities
    QColor parseColor(const QString &colorText) const;
    QWidget *createColorSwatch(const QColor &color, const QString &tooltip = "") const;
    
    // UI Components
    QTabWidget *m_tabWidget;
    
    // Filaments tab
    QTableWidget *m_filamentsTable;
    QLineEdit *m_searchLineEdit;
    QPushButton *m_searchButton;
    QPushButton *m_clearSearchButton;
    QLabel *m_filamentCountLabel;
    
    // Add filament tab
    QLineEdit *m_brandLineEdit;
    QLineEdit *m_colorLineEdit;
    QComboBox *m_typeComboBox;
    QSpinBox *m_spoolCountSpinBox;
    QDoubleSpinBox *m_weightSpinBox;
    QDoubleSpinBox *m_costSpinBox;
    QComboBox *m_currencyComboBox;
    QTextEdit *m_notesTextEdit;
    QPushButton *m_addButton;
    QPushButton *m_clearButton;
    
    // Cost analysis tab
    QLabel *m_totalValueLabel;
    QLabel *m_totalWeightLabel;
    QLabel *m_avgCostLabel;
    QLabel *m_filamentCountLabel2;
    QLabel *m_cheapestLabel;
    QLabel *m_expensiveLabel;
    QPushButton *m_refreshAnalysisButton;
    
    // Inventory tab
    QLabel *m_totalSpoolsLabel;
    QLabel *m_totalTypesLabel;
    QLabel *m_totalBrandsLabel;
    QTableWidget *m_typeTable;
    QTableWidget *m_brandTable;
    QPushButton *m_refreshInventoryButton;
    
    // Actions
    QAction *m_addAction;
    QAction *m_editAction;
    QAction *m_deleteAction;
    QAction *m_refreshAction;
    QAction *m_searchAction;
#ifdef HAVE_CHARTS
    QAction *m_costAnalysisAction;
#endif
    QAction *m_inventoryAction;
    QAction *m_exportAction;
    QAction *m_importAction;
    QAction *m_aboutAction;
    
    // Dialogs
    AddFilamentDialog *m_addDialog;
#ifdef HAVE_CHARTS
    CostAnalysisDialog *m_costDialog;
#endif
    SearchDialog *m_searchDialog;
    
    // Database
    Database *m_database;
    
    // Data
    QList<Database::Filament> m_filaments;
    Database::CostAnalysis m_costAnalysis;
    Database::InventorySummary m_inventorySummary;
    
    bool m_dataLoaded;
};

#endif // MAINWINDOW_H
