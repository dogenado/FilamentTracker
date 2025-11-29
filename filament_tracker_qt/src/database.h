#ifndef DATABASE_H
#define DATABASE_H

#include <QObject>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>
#include <QList>
#include <QMap>
#include <QString>
#include <QDateTime>
#include <memory>

class Database : public QObject
{
    Q_OBJECT

public:
    explicit Database(QObject *parent = nullptr);
    ~Database();
    
    // Make m_db accessible to main window for print settings updates
    friend class MainWindow;
    
    bool initialize();
    void close();
    
    // Database path
    QString databasePath() const { return m_dbPath; }
    void setDatabasePath(const QString &path);
    
    // Filament operations
    struct Filament {
        int id;
        QString brand;
        QString color;
        QString colorHex;
        QString filamentType;
        int spoolCount;
        double spoolWeight;
        double spoolCost;
        QString currency;
        QString createdDate;
        QString notes;
        
        // Print settings
        int nozzleTemp;
        int bedTemp;
        int printSpeed;
        double layerHeight;
        int infillPercentage;
        double extrusionMultiplier;
        double scalingX;
        double scalingY;
        double scalingZ;
        double retractionDistance;
        int retractionSpeed;
        QString settingsNotes;
    };
    
public:
    QList<Filament> getAllFilaments();
    Filament getFilamentById(int id);
    bool addFilament(const Filament &filament);
    bool updateFilament(const Filament &filament);
    bool deleteFilament(int id);
    QList<Filament> searchFilaments(const QString &searchTerm);
    
    // Cost analysis
    struct CostAnalysis {
        double totalValue;
        double totalWeight;
        double averageCostPerGram;
        Filament cheapestFilament;
        Filament mostExpensiveFilament;
        int filamentsWithCosts;
        QList<Filament> allFilaments;
    };
    
    CostAnalysis getCostAnalysis();
    
    // Inventory summary
    struct InventorySummary {
        int totalSpools;
        int totalTypes;
        int totalBrands;
        QMap<QString, int> byType;
        QMap<QString, int> byBrand;
    };
    
    InventorySummary getInventorySummary();
    
    // Print settings
    bool addPrintSettings(int filamentId, const Filament &settings);
    bool updatePrintSettings(int filamentId, const Filament &settings);
    bool deletePrintSettings(int filamentId);
    
    // Data export/import
    QString exportData();
    bool importData(const QString &jsonData);
    
signals:
    void databaseError(const QString &error);
    void dataChanged();

private:
    void createTables();
    bool tableExists(const QString &tableName);
    void migrateDatabase();
    
    QSqlDatabase m_db;
    QString m_dbPath;
    bool m_initialized;
};

#endif // DATABASE_H
