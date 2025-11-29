# Changelog

All notable changes to the 3D Printing Filament Tracker.

## [3.0.2] - 2025-11-28

### Fixed
- **Color Field Alignment**: Fixed inline alignment in add/edit filament dialog
  - Color text box, preview swatch, and picker button now properly aligned
  - Removed unnecessary widget container for better form layout
  - Optimized spacing and sizing for consistency with other form fields

- **Text Visibility**: Improved color column text readability in main table
  - Removed explicit dark gray styling that made text barely legible
  - Color text now uses default table text color for consistency
  - Maintained visual color swatches while fixing text legibility

## [3.0.1] - 2025-11-28

### Added
- **Color Picker System**: Visual color selection for filaments
  - System color dialog with hex color support
  - Live color preview in add/edit filament dialog
  - Color swatches displayed in main filament table
  - Support for both hex values and common color names

### UI Improvements
- **Enhanced Color Display**: 
  - Visual color swatches in filament table
  - Color picker button (🎨) in add/edit dialog
  - Automatic hex value insertion from color picker
  - Support for 15+ common color names

- **Status Bar Fix**: Resolved text artifacting issues
  - Improved widget layout with proper spacing
  - Permanent widget positioning to prevent overlap
  - Clean, non-overlapping status bar display

### Technical
- **Color Parser**: Robust color parsing supporting hex and named colors
- **Widget Enhancement**: Custom color swatch widgets for table display
- **Dialog Improvements**: Enhanced add/edit filament dialog with color controls

## [3.0.0] - 2025-11-28

### Added
- **Complete Qt GUI Feature Parity**: GUI now matches all terminal app functionality
  - Full print settings management in GUI
  - Complete filament editing capabilities
  - Enhanced search with print settings display
  - Print settings data in export/import

### GUI Features
- **Print Settings Management**: 
  - Temperature settings (nozzle, bed)
  - Print parameters (speed, layer height, infill)
  - Extrusion multipliers and scaling factors
  - Retraction settings
  - Settings notes

- **Enhanced Filament Table**: Added print settings columns
  - Nozzle temperature display
  - Bed temperature display
  - Print speed display
  - Layer height display

- **Complete Edit Functionality**: Full filament and print settings editing
- **Updated Search Dialog**: Shows print settings in results
- **Enhanced Export/Import**: Includes all print settings data

### Database
- **New Methods**: `updatePrintSettings()`, `deletePrintSettings()`
- **Enhanced Compatibility**: Full data sync between terminal and GUI

### Technical
- **Improved Dialog Management**: Better memory management for dialogs
- **Enhanced Table Display**: Optimized column layouts for print settings
- **Updated Build**: Successful compilation with all new features

## [3.0.0] - 2025-11-26

### Added
- **Native Qt GUI Application**: Desktop interface built with C++/Qt6
  - Professional dark theme with modern widgets
  - Tabbed interface: Filaments, Add Filament, Inventory, Search
  - Real-time data updates with direct SQLite integration
  - Cross-platform native performance

- **Dual Interface Support**: Both terminal and GUI interfaces available
  - Terminal app: Python-based CLI with full functionality
  - GUI app: Native C++/Qt application with core features
  - Shared database: Both interfaces use the same `filaments.db`

- **Enhanced Build System**: 
  - CMake configuration for cross-platform builds
  - Automated build script (`build_qt.sh`)
  - Conditional Qt Charts support

### GUI Features (Initial Implementation)
- **Filament Management**: View complete filament inventory
- **Add Filaments**: Form-based filament creation with validation
- **Search Functionality**: Advanced search with real-time filtering
- **Inventory Summary**: Overview statistics and summaries
- **Database Integration**: Full compatibility with terminal app data

## [2.0.0] - 2025-11-25

### Added
- **Cost Management System**: Complete cost tracking and analysis
  - Cost per gram calculator with automatic calculations
  - Spool weight and cost tracking with multi-currency support
  - Inventory valuation (total value and weight)
  - Cost comparison tools
  - Comprehensive cost analysis dashboard

- **Enhanced Database Schema**: Added cost-related columns
  - `spool_weight` (REAL): Weight of spool in grams
  - `spool_cost` (REAL): Cost per spool
  - `currency` (TEXT): Currency code (default: USD)

- **New Menu Options**:
  - Option 6: Update cost information
  - Option 7: Cost analysis dashboard

- **Database Migration**: Automatic migration for existing installations

## [1.0.0] - 2025-11-25

### Added
- **Core Filament Management**:
  - Brand, color, and type tracking
  - Spool count inventory management
  - Custom notes system

- **Print Settings Tracking**:
  - Temperature settings (nozzle and bed)
  - Print parameters (speed, layer height, infill)
  - Extrusion multipliers and scaling factors
  - Retraction settings

- **Search & Organization**:
  - Search functionality by brand, color, or type
  - Inventory summary with statistics
  - Detailed filament listings

- **Data Management**:
  - SQLite database storage
  - JSON export/import functionality
  - Data integrity with foreign key relationships

- **User Interface**:
  - Interactive terminal-based menu system
  - Comprehensive input validation
  - User-friendly error messages and confirmations