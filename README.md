# 3D Printing Filament Tracker

A comprehensive terminal-based application for tracking 3D printing filament inventory and print settings. This tool helps you manage your filament collection, track print parameters, and maintain an organized inventory.

## Features

### 📦 Filament Management
- **Brand tracking**: Record filament manufacturers (e.g., Prusa, eSUN, Hatchbox)
- **Color cataloging**: Organize by color names and codes
- **Type classification**: Support for PLA, ABS, PETG, TPU, and custom types
- **Spool inventory**: Track quantity of each filament type
- **Notes system**: Add custom notes for each filament

### ⚙️ Print Settings Tracking
- **Temperature settings**: Nozzle and bed temperatures
- **Print parameters**: Speed, layer height, infill percentage
- **Extrusion modifiers**: Multiplier adjustments for flow calibration
- **Scaling factors**: X, Y, Z axis scaling for dimensional accuracy
- **Retraction settings**: Distance and speed for stringing prevention
- **Custom notes**: Additional settings and observations

### 🔍 Search & Organization
- **Search functionality**: Find filaments by brand, color, or type
- **Inventory summary**: Overview of total spools, types, and brands
- **Detailed listings**: Complete filament information with settings

### 💾 Data Management
- **SQLite database**: Persistent local storage
- **Export/Import**: JSON format for backup and sharing
- **Data integrity**: Foreign key relationships and validation

## Installation

1. **Prerequisites**: Python 3.6 or higher
2. **Download**: Save `filament_tracker.py` to your desired directory
3. **Make executable** (optional):
   ```bash
   chmod +x filament_tracker.py
   ```

## Usage

### Running the Application

```bash
python3 filament_tracker.py
```

### Main Menu Options

1. **Add new filament** - Create a new filament entry
2. **Add print settings for existing filament** - Attach settings to existing filaments
3. **List all filaments** - Display complete inventory
4. **Search filaments** - Find specific filaments
5. **Update spool count** - Modify inventory quantities
6. **Delete filament** - Remove filaments and associated settings
7. **Inventory summary** - Overview statistics
8. **Export data** - Backup to JSON file
9. **Import data** - Restore from JSON file
10. **Exit** - Close application

### Adding Filaments

When adding a filament, you'll be prompted for:
- **Brand**: Manufacturer name
- **Color**: Filament color
- **Filament type**: PLA, ABS, PETG, etc.
- **Spool count**: Number of spools (default: 1)
- **Notes**: Optional additional information

### Print Settings

The application tracks comprehensive print parameters:

#### Temperature Settings
- Nozzle temperature (°C)
- Bed temperature (°C)

#### Print Parameters
- Print speed (mm/s)
- Layer height (mm)
- Infill percentage (%)

#### Extrusion & Scaling
- Extrusion multiplier (default: 1.0)
- X-axis scaling factor (default: 1.0)
- Y-axis scaling factor (default: 1.0)
- Z-axis scaling factor (default: 1.0)

#### Retraction Settings
- Retraction distance (mm)
- Retraction speed (mm/s)

### Example Workflow

1. **Start the application**:
   ```bash
   python3 filament_tracker.py
   ```

2. **Add your first filament**:
   - Select option 1
   - Enter: Brand = "Prusa", Color = "Galaxy Black", Type = "PLA"
   - Enter spool count: 3
   - Add notes: "Premium quality, great for detailed prints"

3. **Add print settings**:
   - When prompted, choose to add settings
   - Enter nozzle temp: 200
   - Enter bed temp: 60
   - Enter print speed: 50
   - Set layer height: 0.2
   - Set infill: 20%

4. **View your inventory**:
   - Select option 3 to see all filaments
   - Select option 7 for inventory summary

### Data Storage

- **Database file**: `filaments.db` (SQLite format)
- **Export files**: JSON format with timestamp
- **Location**: Same directory as the application

### Export/Import

**Export data**:
- Creates timestamped JSON backup
- Includes all filaments and settings
- Useful for sharing or backup

**Import data**:
- Restores from JSON backup
- Maintains data relationships
- Handles missing fields gracefully

## Database Schema

### Filaments Table
```sql
CREATE TABLE filaments (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    brand TEXT NOT NULL,
    color TEXT NOT NULL,
    filament_type TEXT NOT NULL,
    spool_count INTEGER DEFAULT 1,
    created_date TEXT DEFAULT CURRENT_TIMESTAMP,
    notes TEXT
);
```

### Print Settings Table
```sql
CREATE TABLE print_settings (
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
);
```

## Tips for Use

### Best Practices
1. **Consistent naming**: Use standard brand and color names
2. **Regular updates**: Keep spool counts current
3. **Settings documentation**: Record successful print parameters
4. **Backup regularly**: Export data periodically

### Common Workflows
- **New filament testing**: Add filament, test prints, record successful settings
- **Inventory management**: Regular spool count updates
- **Settings optimization**: Update settings as you refine parameters
- **Data backup**: Export before major changes

### Troubleshooting
- **Database errors**: Check file permissions in application directory
- **Import failures**: Verify JSON file format and structure
- **Search issues**: Use partial matches for brand/color names

## Future Enhancements

Potential features for future versions:
- GUI interface option
- Print history tracking
- Cost per gram calculations
- Supplier information
- Print failure analysis
- Material property database
- Integration with slicer software

## License

This tool is provided as-is for personal use. Feel free to modify and adapt for your needs.

## Support

For issues or suggestions, please refer to the application's error messages and ensure you're using Python 3.6+ with standard library modules only.