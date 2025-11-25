# 3D Printing Filament Tracker

A comprehensive terminal-based application for tracking 3D printing filament inventory, print settings, and cost analysis. This tool helps you manage your filament collection, track print parameters, analyze costs per gram, and maintain an organized inventory with detailed cost insights.

## Features

### 📦 Filament Management
- **Brand tracking**: Record filament manufacturers (e.g., Prusa, eSUN, Hatchbox)
- **Color cataloging**: Organize by color names and codes
- **Type classification**: Support for PLA, ABS, PETG, TPU, and custom types
- **Spool inventory**: Track quantity of each filament type
- **Cost tracking**: Record spool weight, cost, and currency for cost analysis
- **Notes system**: Add custom notes for each filament

### 💰 Cost Management & Analysis
- **Cost per gram calculator**: Automatic calculation from spool weight and cost
- **Inventory valuation**: Total value and weight tracking across all filaments
- **Cost comparison**: Identify cheapest and most expensive filaments
- **Multi-currency support**: Track costs in different currencies
- **Cost analysis dashboard**: Comprehensive cost breakdown and statistics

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
3. **Optional files**:
   - `demo.py` - Demo script with sample data
   - `CHANGELOG.md` - Version history and changes
   - `UNLICENSE` - License information
4. **Make executable** (optional):
   ```bash
   chmod +x filament_tracker.py
   ```

## Usage

### Running the Application

```bash
python3 filament_tracker.py
```

### Main Menu Options

1. **Add new filament** - Create a new filament entry with optional cost information
2. **Add print settings for existing filament** - Attach settings to existing filaments
3. **List all filaments** - Display complete inventory with cost information
4. **Search filaments** - Find specific filaments
5. **Update spool count** - Modify inventory quantities
6. **Update cost information** - Add or modify cost data for existing filaments
7. **Cost analysis** - View comprehensive cost analysis and comparisons
8. **Delete filament** - Remove filaments and associated settings
9. **Inventory summary** - Overview statistics
10. **Export data** - Backup to JSON file
11. **Import data** - Restore from JSON file
12. **About/Version** - View application information and version details
13. **Exit** - Close application

### Adding Filaments

When adding a filament, you'll be prompted for:
- **Brand**: Manufacturer name
- **Color**: Filament color
- **Filament type**: PLA, ABS, PETG, etc.
- **Spool count**: Number of spools (default: 1)
- **Cost information** (optional):
  - **Spool weight**: Weight in grams (e.g., 1000 for 1kg)
  - **Spool cost**: Cost per spool (e.g., 29.99)
  - **Currency**: Currency code (default: USD)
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
   - Enter cost information (optional):
     - Spool weight: 1000 (for 1kg spool)
     - Spool cost: 29.99
     - Currency: USD
   - Add notes: "Premium quality, great for detailed prints"

3. **Add print settings**:
   - When prompted, choose to add settings
   - Enter nozzle temp: 200
   - Enter bed temp: 60
   - Enter print speed: 50
   - Set layer height: 0.2
   - Set infill: 20%

4. **View your inventory**:
   - Select option 3 to see all filaments with cost information
   - Select option 7 for cost analysis and comparisons
   - Select option 9 for inventory summary

5. **Update cost information**:
   - Select option 6 to add or modify cost data for existing filaments
   - Useful when you purchase new spools or find better deals

### Data Storage

- **Database file**: `filaments.db` (SQLite format)
- **Export files**: JSON format with timestamp
- **Location**: Same directory as the application

### Export/Import

**Export data**:
- Creates timestamped JSON backup
- Includes all filaments, settings, and cost information
- Useful for sharing or backup

**Import data**:
- Restores from JSON backup
- Maintains data relationships
- Handles missing cost fields gracefully (backward compatibility)
- Automatically migrates existing databases to include cost columns

## Database Schema

### Filaments Table
```sql
CREATE TABLE filaments (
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
4. **Cost tracking**: Add spool weight and cost for better purchasing decisions
5. **Backup regularly**: Export data periodically

### Common Workflows
- **New filament testing**: Add filament, test prints, record successful settings
- **Inventory management**: Regular spool count updates
- **Settings optimization**: Update settings as you refine parameters
- **Cost analysis**: Use cost analysis to identify best value filaments
- **Purchasing decisions**: Compare cost per gram across different brands and types
- **Data backup**: Export before major changes

### Troubleshooting
- **Database errors**: Check file permissions in application directory
- **Import failures**: Verify JSON file format and structure
- **Search issues**: Use partial matches for brand/color names

## Future Enhancements

Potential features for future versions:
- GUI interface option
- Print history tracking
- Supplier information management
- Print failure analysis
- Material property database
- Integration with slicer software
- Price tracking and alerts
- Multi-currency conversion
- Cost trend analysis

## License

This project is released under [The Unlicense](https://unlicense.org/), which is a public domain dedication. This means:

- ✅ **Free to use**: Anyone can use this software for any purpose
- ✅ **Free to modify**: You can modify and adapt the code to your needs
- ✅ **Free to distribute**: You can share or redistribute the software
- ✅ **No restrictions**: No copyright, patents, or other legal restrictions

For the full legal text, see the [UNLICENSE](UNLICENSE) file in this repository.

## Changelog

For detailed information about changes between versions, see [CHANGELOG.md](CHANGELOG.md).

### Version 2.0.0 (Current)
- **Major Update**: Added comprehensive cost management system
- Cost per gram calculator with automatic calculations
- Inventory valuation and cost analysis dashboard
- Multi-currency support
- Enhanced database schema with cost fields
- Database migration for existing installations

### Version 1.0.0
- Initial release with core filament management features
- Print settings tracking
- Search and organization tools
- Data export/import functionality

## Support

For issues or suggestions, please refer to the application's error messages and ensure you're using Python 3.6+ with standard library modules only.