#include "database.h"
#include <QCoreApplication>
#include <QDir>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QStandardPaths>
#include <QDebug>

Database::Database(QObject *parent)
    : QObject(parent)
    , m_initialized(false)
{
    // Set default database path
    QString appDataPath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(appDataPath);
    m_dbPath = appDataPath + "/filaments.db";
    
    // Check if database exists in current directory first
    QFileInfo currentDb("filaments.db");
    if (currentDb.exists()) {
        m_dbPath = currentDb.absoluteFilePath();
    }
}

Database::~Database()
{
    close();
}

bool Database::initialize()
{
    if (m_initialized) {
        return true;
    }
    
    // Add database connection
    m_db = QSqlDatabase::addDatabase("QSQLITE");
    m_db.setDatabaseName(m_dbPath);
    
    if (!m_db.open()) {
        emit databaseError("Failed to open database: " + m_db.lastError().text());
        return false;
    }
    
    // Create tables if they don't exist
    createTables();
    
    // Migrate database if needed
    migrateDatabase();
    
    m_initialized = true;
    qDebug() << "Database initialized at:" << m_dbPath;
    return true;
}

void Database::close()
{
    if (m_db.isOpen()) {
        m_db.close();
    }
    m_initialized = false;
}

void Database::setDatabasePath(const QString &path)
{
    if (m_initialized) {
        close();
    }
    m_dbPath = path;
}

void Database::createTables()
{
    QSqlQuery query(m_db);
    
    // Create filaments table
    QString createFilamentsTable = R"(
        CREATE TABLE IF NOT EXISTS filaments (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            brand TEXT NOT NULL,
            color TEXT NOT NULL,
            filament_type TEXT NOT NULL,
            spool_count INTEGER DEFAULT 1,
            spool_weight REAL,
            spool_cost REAL,
            currency TEXT DEFAULT 'USD',
            created_date TEXT DEFAULT CURRENT_TIMESTAMP,
            notes TEXT
        )
    )";
    
    if (!query.exec(createFilamentsTable)) {
        emit databaseError("Failed to create filaments table: " + query.lastError().text());
        return;
    }
    
    // Create print_settings table
    QString createPrintSettingsTable = R"(
        CREATE TABLE IF NOT EXISTS print_settings (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            filament_id INTEGER,
            nozzle_temp INTEGER,
            bed_temp INTEGER,
            print_speed INTEGER,
            layer_height REAL,
            infill_percentage INTEGER,
            extrusion_multiplier REAL DEFAULT 1.0,
            scaling_x REAL DEFAULT 1.0,
            scaling_y REAL DEFAULT 1.0,
            scaling_z REAL DEFAULT 1.0,
            retraction_distance REAL,
            retraction_speed INTEGER,
            notes TEXT,
            created_date TEXT DEFAULT CURRENT_TIMESTAMP,
            FOREIGN KEY (filament_id) REFERENCES filaments (id)
        )
    )";
    
    if (!query.exec(createPrintSettingsTable)) {
        emit databaseError("Failed to create print_settings table: " + query.lastError().text());
        return;
    }
    
    // Check if cost columns exist and add them if they don't
    query.exec("PRAGMA table_info(filaments)");
    QStringList columns;
    while (query.next()) {
        columns << query.value(1).toString();
    }
    
    if (!columns.contains("spool_weight")) {
        query.exec("ALTER TABLE filaments ADD COLUMN spool_weight REAL");
    }
    
    if (!columns.contains("spool_cost")) {
        query.exec("ALTER TABLE filaments ADD COLUMN spool_cost REAL");
    }
    
    if (!columns.contains("currency")) {
        query.exec("ALTER TABLE filaments ADD COLUMN currency TEXT DEFAULT 'USD'");
    }
    
    if (!columns.contains("color_hex")) {
        query.exec("ALTER TABLE filaments ADD COLUMN color_hex TEXT");
    }
}

bool Database::tableExists(const QString &tableName)
{
    QSqlQuery query(m_db);
    query.prepare("SELECT name FROM sqlite_master WHERE type='table' AND name=?");
    query.addBindValue(tableName);
    
    if (query.exec() && query.next()) {
        return true;
    }
    return false;
}

void Database::migrateDatabase()
{
    // Add any database migration logic here
    // For now, just ensure all columns exist
    createTables();
}

QList<Database::Filament> Database::getAllFilaments()
{
    QList<Filament> filaments;
    
    if (!m_initialized) {
        return filaments;
    }
    
    QSqlQuery query(m_db);
    query.prepare(R"(
        SELECT f.id, f.brand, f.color, f.color_hex, f.filament_type, f.spool_count,
               f.spool_weight, f.spool_cost, f.currency, f.created_date, f.notes,
               ps.nozzle_temp, ps.bed_temp, ps.print_speed, ps.layer_height,
               ps.infill_percentage, ps.extrusion_multiplier, ps.scaling_x,
               ps.scaling_y, ps.scaling_z, ps.retraction_distance, ps.retraction_speed
        FROM filaments f
        LEFT JOIN print_settings ps ON f.id = ps.filament_id
        ORDER BY f.brand, f.color
    )");
    
    if (!query.exec()) {
        emit databaseError("Failed to fetch filaments: " + query.lastError().text());
        return filaments;
    }
    
    while (query.next()) {
        Filament filament;
        filament.id = query.value(0).toInt();
        filament.brand = query.value(1).toString();
        filament.color = query.value(2).toString();
        filament.colorHex = query.value(3).toString();
        filament.filamentType = query.value(4).toString();
        filament.spoolCount = query.value(5).toInt();
        filament.spoolWeight = query.value(6).toDouble();
        filament.spoolCost = query.value(7).toDouble();
        filament.currency = query.value(8).toString();
        filament.createdDate = query.value(9).toString();
        filament.notes = query.value(10).toString();
        
        // Print settings
        filament.nozzleTemp = query.value(11).toInt();
        filament.bedTemp = query.value(12).toInt();
        filament.printSpeed = query.value(13).toInt();
        filament.layerHeight = query.value(14).toDouble();
        filament.infillPercentage = query.value(15).toInt();
        filament.extrusionMultiplier = query.value(16).toDouble();
        filament.scalingX = query.value(17).toDouble();
        filament.scalingY = query.value(18).toDouble();
        filament.scalingZ = query.value(19).toDouble();
        filament.retractionDistance = query.value(20).toDouble();
        filament.retractionSpeed = query.value(21).toInt();
        filament.settingsNotes = query.value(22).toString();
        
        filaments.append(filament);
    }
    
    return filaments;
}

Database::Filament Database::getFilamentById(int id)
{
    Filament filament;
    
    if (!m_initialized || id <= 0) {
        return filament;
    }
    
    QSqlQuery query(m_db);
    query.prepare(R"(
        SELECT f.id, f.brand, f.color, f.color_hex, f.filament_type, f.spool_count,
               f.spool_weight, f.spool_cost, f.currency, f.created_date, f.notes,
               ps.nozzle_temp, ps.bed_temp, ps.print_speed, ps.layer_height,
               ps.infill_percentage, ps.extrusion_multiplier, ps.scaling_x,
               ps.scaling_y, ps.scaling_z, ps.retraction_distance, ps.retraction_speed,
               ps.notes as settings_notes
        FROM filaments f
        LEFT JOIN print_settings ps ON f.id = ps.filament_id
        WHERE f.id = ?
    )");
    query.addBindValue(id);
    
    if (query.exec() && query.next()) {
        filament.id = query.value(0).toInt();
        filament.brand = query.value(1).toString();
        filament.color = query.value(2).toString();
        filament.colorHex = query.value(3).toString();
        filament.filamentType = query.value(4).toString();
        filament.spoolCount = query.value(5).toInt();
        filament.spoolWeight = query.value(6).toDouble();
        filament.spoolCost = query.value(7).toDouble();
        filament.currency = query.value(8).toString();
        filament.createdDate = query.value(9).toString();
        filament.notes = query.value(10).toString();
        
        // Print settings
        filament.nozzleTemp = query.value(11).toInt();
        filament.bedTemp = query.value(12).toInt();
        filament.printSpeed = query.value(13).toInt();
        filament.layerHeight = query.value(14).toDouble();
        filament.infillPercentage = query.value(15).toInt();
        filament.extrusionMultiplier = query.value(16).toDouble();
        filament.scalingX = query.value(17).toDouble();
        filament.scalingY = query.value(18).toDouble();
        filament.scalingZ = query.value(19).toDouble();
        filament.retractionDistance = query.value(20).toDouble();
        filament.retractionSpeed = query.value(21).toInt();
        filament.settingsNotes = query.value(22).toString();
    }
    
    return filament;
}

bool Database::addFilament(const Filament &filament)
{
    if (!m_initialized) {
        return false;
    }
    
    QSqlQuery query(m_db);
    query.prepare(R"(
        INSERT INTO filaments (brand, color, color_hex, filament_type, spool_count, 
                              spool_weight, spool_cost, currency, notes)
        VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?)
    )");
    
    query.addBindValue(filament.brand);
    query.addBindValue(filament.color);
    query.addBindValue(filament.colorHex);
    query.addBindValue(filament.filamentType);
    query.addBindValue(filament.spoolCount);
    query.addBindValue(filament.spoolWeight);
    query.addBindValue(filament.spoolCost);
    query.addBindValue(filament.currency);
    query.addBindValue(filament.notes);
    
    if (!query.exec()) {
        emit databaseError("Failed to add filament: " + query.lastError().text());
        return false;
    }
    
    emit dataChanged();
    return true;
}

bool Database::updateFilament(const Filament &filament)
{
    if (!m_initialized || filament.id <= 0) {
        return false;
    }
    
    QSqlQuery query(m_db);
    query.prepare(R"(
        UPDATE filaments SET brand=?, color=?, color_hex=?, filament_type=?, spool_count=?,
                            spool_weight=?, spool_cost=?, currency=?, notes=?
        WHERE id=?
    )");
    
    query.addBindValue(filament.brand);
    query.addBindValue(filament.color);
    query.addBindValue(filament.colorHex);
    query.addBindValue(filament.filamentType);
    query.addBindValue(filament.spoolCount);
    query.addBindValue(filament.spoolWeight);
    query.addBindValue(filament.spoolCost);
    query.addBindValue(filament.currency);
    query.addBindValue(filament.notes);
    query.addBindValue(filament.id);
    
    if (!query.exec()) {
        emit databaseError("Failed to update filament: " + query.lastError().text());
        return false;
    }
    
    emit dataChanged();
    return true;
}

bool Database::deleteFilament(int id)
{
    if (!m_initialized || id <= 0) {
        return false;
    }
    
    QSqlQuery query(m_db);
    
    // Delete print settings first (due to foreign key constraint)
    query.prepare("DELETE FROM print_settings WHERE filament_id = ?");
    query.addBindValue(id);
    query.exec();
    
    // Then delete the filament
    query.prepare("DELETE FROM filaments WHERE id = ?");
    query.addBindValue(id);
    
    if (!query.exec()) {
        emit databaseError("Failed to delete filament: " + query.lastError().text());
        return false;
    }
    
    emit dataChanged();
    return true;
}

QList<Database::Filament> Database::searchFilaments(const QString &searchTerm)
{
    QList<Filament> filaments;
    
    if (!m_initialized || searchTerm.trimmed().isEmpty()) {
        return filaments;
    }
    
    QSqlQuery query(m_db);
    query.prepare(R"(
        SELECT f.id, f.brand, f.color, f.color_hex, f.filament_type, f.spool_count,
               f.spool_weight, f.spool_cost, f.currency, f.created_date, f.notes,
               ps.nozzle_temp, ps.bed_temp, ps.print_speed, ps.layer_height,
               ps.infill_percentage, ps.extrusion_multiplier, ps.scaling_x,
               ps.scaling_y, ps.scaling_z, ps.retraction_distance, ps.retraction_speed
        FROM filaments f
        LEFT JOIN print_settings ps ON f.id = ps.filament_id
        WHERE f.brand LIKE ? OR f.color LIKE ? OR f.filament_type LIKE ?
        ORDER BY f.brand, f.color
    )");
    
    QString searchPattern = "%" + searchTerm + "%";
    query.addBindValue(searchPattern);
    query.addBindValue(searchPattern);
    query.addBindValue(searchPattern);
    
    if (!query.exec()) {
        emit databaseError("Failed to search filaments: " + query.lastError().text());
        return filaments;
    }
    
    while (query.next()) {
        Filament filament;
        filament.id = query.value(0).toInt();
        filament.brand = query.value(1).toString();
        filament.color = query.value(2).toString();
        filament.colorHex = query.value(3).toString();
        filament.filamentType = query.value(4).toString();
        filament.spoolCount = query.value(5).toInt();
        filament.spoolWeight = query.value(6).toDouble();
        filament.spoolCost = query.value(7).toDouble();
        filament.currency = query.value(8).toString();
        filament.createdDate = query.value(9).toString();
        filament.notes = query.value(10).toString();
        
        // Print settings
        filament.nozzleTemp = query.value(11).toInt();
        filament.bedTemp = query.value(12).toInt();
        filament.printSpeed = query.value(13).toInt();
        filament.layerHeight = query.value(14).toDouble();
        filament.infillPercentage = query.value(15).toInt();
        filament.extrusionMultiplier = query.value(16).toDouble();
        filament.scalingX = query.value(17).toDouble();
        filament.scalingY = query.value(18).toDouble();
        filament.scalingZ = query.value(19).toDouble();
        filament.retractionDistance = query.value(20).toDouble();
        filament.retractionSpeed = query.value(21).toInt();
        filament.settingsNotes = query.value(22).toString();
        
        filaments.append(filament);
    }
    
    return filaments;
}

Database::CostAnalysis Database::getCostAnalysis()
{
    CostAnalysis analysis;
    
    if (!m_initialized) {
        return analysis;
    }
    
    QSqlQuery query(m_db);
    query.prepare(R"(
        SELECT id, brand, color, filament_type, spool_weight, spool_cost, currency, spool_count
        FROM filaments
        WHERE spool_weight IS NOT NULL AND spool_cost IS NOT NULL AND spool_weight > 0
    )");
    
    if (!query.exec()) {
        emit databaseError("Failed to get cost analysis: " + query.lastError().text());
        return analysis;
    }
    
    QList<Filament> filamentsWithCosts;
    double totalValue = 0.0;
    double totalWeight = 0.0;
    
    while (query.next()) {
        Filament filament;
        filament.id = query.value(0).toInt();
        filament.brand = query.value(1).toString();
        filament.color = query.value(2).toString();
        filament.filamentType = query.value(3).toString();
        filament.spoolWeight = query.value(4).toDouble();
        filament.spoolCost = query.value(5).toDouble();
        filament.currency = query.value(6).toString();
        filament.spoolCount = query.value(7).toInt();
        
        double costPerGram = filament.spoolCost / filament.spoolWeight;
        totalValue += filament.spoolCost * filament.spoolCount;
        totalWeight += filament.spoolWeight * filament.spoolCount;
        
        filamentsWithCosts.append(filament);
    }
    
    analysis.totalValue = totalValue;
    analysis.totalWeight = totalWeight;
    analysis.filamentsWithCosts = filamentsWithCosts.size();
    analysis.allFilaments = filamentsWithCosts;
    
    if (totalWeight > 0) {
        analysis.averageCostPerGram = totalValue / totalWeight;
    }
    
    // Find cheapest and most expensive
    if (!filamentsWithCosts.isEmpty()) {
        Filament cheapest = filamentsWithCosts.first();
        Filament mostExpensive = filamentsWithCosts.first();
        
        for (const Filament &filament : filamentsWithCosts) {
            double costPerGram = filament.spoolCost / filament.spoolWeight;
            double cheapestCost = cheapest.spoolCost / cheapest.spoolWeight;
            double expensiveCost = mostExpensive.spoolCost / mostExpensive.spoolWeight;
            
            if (costPerGram < cheapestCost) {
                cheapest = filament;
            }
            if (costPerGram > expensiveCost) {
                mostExpensive = filament;
            }
        }
        
        analysis.cheapestFilament = cheapest;
        analysis.mostExpensiveFilament = mostExpensive;
    }
    
    return analysis;
}

Database::InventorySummary Database::getInventorySummary()
{
    InventorySummary summary;
    
    if (!m_initialized) {
        return summary;
    }
    
    // Total spools
    QSqlQuery query(m_db);
    query.prepare("SELECT SUM(spool_count) FROM filaments");
    if (query.exec() && query.next()) {
        summary.totalSpools = query.value(0).toInt();
    }
    
    // Count by filament type
    query.prepare("SELECT filament_type, SUM(spool_count) FROM filaments GROUP BY filament_type");
    if (query.exec()) {
        while (query.next()) {
            summary.byType[query.value(0).toString()] = query.value(1).toInt();
        }
    }
    
    // Count by brand
    query.prepare("SELECT brand, SUM(spool_count) FROM filaments GROUP BY brand");
    if (query.exec()) {
        while (query.next()) {
            summary.byBrand[query.value(0).toString()] = query.value(1).toInt();
        }
    }
    
    summary.totalTypes = summary.byType.size();
    summary.totalBrands = summary.byBrand.size();
    
    return summary;
}

bool Database::addPrintSettings(int filamentId, const Filament &settings)
{
    if (!m_initialized || filamentId <= 0) {
        return false;
    }
    
    QSqlQuery query(m_db);
    query.prepare(R"(
        INSERT INTO print_settings (filament_id, nozzle_temp, bed_temp, print_speed,
                                   layer_height, infill_percentage, extrusion_multiplier,
                                   scaling_x, scaling_y, scaling_z, retraction_distance,
                                   retraction_speed, notes)
        VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    )");
    
    query.addBindValue(filamentId);
    query.addBindValue(settings.nozzleTemp);
    query.addBindValue(settings.bedTemp);
    query.addBindValue(settings.printSpeed);
    query.addBindValue(settings.layerHeight);
    query.addBindValue(settings.infillPercentage);
    query.addBindValue(settings.extrusionMultiplier);
    query.addBindValue(settings.scalingX);
    query.addBindValue(settings.scalingY);
    query.addBindValue(settings.scalingZ);
    query.addBindValue(settings.retractionDistance);
    query.addBindValue(settings.retractionSpeed);
    query.addBindValue(settings.settingsNotes);
    
    if (!query.exec()) {
        emit databaseError("Failed to add print settings: " + query.lastError().text());
        return false;
    }
    
    emit dataChanged();
    return true;
}

bool Database::updatePrintSettings(int filamentId, const Filament &settings)
{
    if (!m_initialized || filamentId <= 0) {
        return false;
    }
    
    // Delete existing settings first
    deletePrintSettings(filamentId);
    
    // Add new settings
    return addPrintSettings(filamentId, settings);
}

bool Database::deletePrintSettings(int filamentId)
{
    if (!m_initialized || filamentId <= 0) {
        return false;
    }
    
    QSqlQuery query(m_db);
    query.prepare("DELETE FROM print_settings WHERE filament_id = ?");
    query.addBindValue(filamentId);
    
    if (!query.exec()) {
        emit databaseError("Failed to delete print settings: " + query.lastError().text());
        return false;
    }
    
    emit dataChanged();
    return true;
}

QString Database::exportData()
{
    QJsonObject root;
    root["export_date"] = QDateTime::currentDateTime().toString(Qt::ISODate);
    
    QJsonArray filamentsArray;
    QList<Filament> filaments = getAllFilaments();
    
    for (const Filament &filament : filaments) {
        QJsonObject filamentObj;
        filamentObj["id"] = filament.id;
        filamentObj["brand"] = filament.brand;
        filamentObj["color"] = filament.color;
        filamentObj["filament_type"] = filament.filamentType;
        filamentObj["spool_count"] = filament.spoolCount;
        filamentObj["spool_weight"] = filament.spoolWeight;
        filamentObj["spool_cost"] = filament.spoolCost;
        filamentObj["currency"] = filament.currency;
        filamentObj["created_date"] = filament.createdDate;
        filamentObj["notes"] = filament.notes;
        
        // Print settings
        filamentObj["nozzle_temp"] = filament.nozzleTemp;
        filamentObj["bed_temp"] = filament.bedTemp;
        filamentObj["print_speed"] = filament.printSpeed;
        filamentObj["layer_height"] = filament.layerHeight;
        filamentObj["infill_percentage"] = filament.infillPercentage;
        filamentObj["extrusion_multiplier"] = filament.extrusionMultiplier;
        filamentObj["scaling_x"] = filament.scalingX;
        filamentObj["scaling_y"] = filament.scalingY;
        filamentObj["scaling_z"] = filament.scalingZ;
        filamentObj["retraction_distance"] = filament.retractionDistance;
        filamentObj["retraction_speed"] = filament.retractionSpeed;
        filamentObj["settings_notes"] = filament.settingsNotes;
        
        filamentsArray.append(filamentObj);
    }
    
    root["filaments"] = filamentsArray;
    
    QJsonDocument doc(root);
    return doc.toJson(QJsonDocument::Indented);
}

bool Database::importData(const QString &jsonData)
{
    QJsonDocument doc = QJsonDocument::fromJson(jsonData.toUtf8());
    
    if (doc.isNull() || !doc.isObject()) {
        emit databaseError("Invalid JSON format");
        return false;
    }
    
    QJsonObject root = doc.object();
    QJsonArray filamentsArray = root["filaments"].toArray();
    
    for (const QJsonValue &value : filamentsArray) {
        QJsonObject filamentObj = value.toObject();
        
        Filament filament;
        filament.brand = filamentObj["brand"].toString();
        filament.color = filamentObj["color"].toString();
        filament.filamentType = filamentObj["filament_type"].toString();
        filament.spoolCount = filamentObj["spool_count"].toInt();
        filament.spoolWeight = filamentObj["spool_weight"].toDouble();
        filament.spoolCost = filamentObj["spool_cost"].toDouble();
        filament.currency = filamentObj["currency"].toString();
        filament.notes = filamentObj["notes"].toString();
        
        // Print settings
        filament.nozzleTemp = filamentObj["nozzle_temp"].toInt();
        filament.bedTemp = filamentObj["bed_temp"].toInt();
        filament.printSpeed = filamentObj["print_speed"].toInt();
        filament.layerHeight = filamentObj["layer_height"].toDouble();
        filament.infillPercentage = filamentObj["infill_percentage"].toInt();
        filament.extrusionMultiplier = filamentObj["extrusion_multiplier"].toDouble();
        filament.scalingX = filamentObj["scaling_x"].toDouble();
        filament.scalingY = filamentObj["scaling_y"].toDouble();
        filament.scalingZ = filamentObj["scaling_z"].toDouble();
        filament.retractionDistance = filamentObj["retraction_distance"].toDouble();
        filament.retractionSpeed = filamentObj["retraction_speed"].toInt();
        filament.settingsNotes = filamentObj["settings_notes"].toString();
        
        if (addFilament(filament)) {
            // Add print settings if any are specified
            if (filament.nozzleTemp > 0 || filament.bedTemp > 0 || filament.printSpeed > 0 ||
                filament.layerHeight > 0.0 || filament.infillPercentage > 0 || 
                filament.extrusionMultiplier != 1.0 || filament.scalingX != 1.0 || 
                filament.scalingY != 1.0 || filament.scalingZ != 1.0 || 
                filament.retractionDistance > 0.0 || filament.retractionSpeed > 0 ||
                !filament.settingsNotes.isEmpty()) {
                
                addPrintSettings(filament.id, filament);
            }
        }
    }
    
    return true;
}
