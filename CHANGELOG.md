# Changelog

All notable changes to the 3D Printing Filament Tracker will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.0.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [3.0.0] - 2025-11-26

### Added
- **Native Qt GUI Application**: Complete desktop interface built with C++/Qt6
  - Professional dark theme with modern widgets
  - Tabbed interface: Filaments, Add, Cost Analysis, Inventory, Search
  - Real-time data updates with direct SQLite integration
  - Cross-platform native performance (no Python dependency)
- **Dual Interface Support**: Both terminal and GUI interfaces available
  - Terminal app: Python-based CLI (existing functionality)
  - GUI app: Native C++/Qt application
  - Shared database: Both interfaces use the same `filaments.db`
- **Enhanced Build System**: 
  - CMake configuration for cross-platform builds
  - Automated build script (`build_qt.sh`)
  - Optional Qt Charts support for cost visualization
- **Improved Project Structure**:
  - Separate `filament_tracker_qt/` directory for GUI application
  - Updated documentation for dual-interface setup
  - Enhanced .gitignore for build artifacts

### Changed
- **Version Update**: Bumped to v3.0.0 for major GUI addition
- **Documentation**: Updated README.md with both interfaces
- **Project Layout**: Reorganized for better maintainability

### Technical
- **Qt6 Integration**: Modern Qt framework with Widgets and SQL modules
- **Database Compatibility**: Maintains full compatibility with existing databases
- **Build Requirements**: Qt6 development packages required for GUI build

## [2.0.0] - 2025-11-25

### Added
- **Cost Management System**: Complete cost tracking and analysis functionality
  - Cost per gram calculator with automatic calculations
  - Spool weight and cost tracking with multi-currency support
  - Inventory valuation (total value and weight)
  - Cost comparison tools to identify cheapest/most expensive filaments
  - Comprehensive cost analysis dashboard
- **Enhanced Database Schema**: Added cost-related columns to filaments table
  - `spool_weight` (REAL): Weight of spool in grams
  - `spool_cost` (REAL): Cost per spool
  - `currency` (TEXT): Currency code (default: USD)
- **New Menu Options**:
  - Option 6: Update cost information for existing filaments
  - Option 7: Cost analysis dashboard with detailed statistics
- **Database Migration**: Automatic migration for existing installations
  - Seamlessly adds cost columns to existing databases
  - Maintains backward compatibility with existing data
- **Enhanced Filament Display**: Cost information shown in filament listings
  - Automatic cost per gram calculation and display
  - Cost summary for each filament when available
- **Improved Import/Export**: Cost data handling in JSON files
  - Export includes all cost information
  - Import gracefully handles missing cost fields
  - Backward compatibility with older export files

### Changed
- **Main Menu**: Expanded from 10 to 12 options to accommodate cost features
- **Filament Input**: Enhanced to include optional cost information during creation
- **Display Functions**: Updated to show cost information when available
- **Database Queries**: Enhanced to include cost fields in all relevant queries

### Technical
- **Version System**: Implemented semantic versioning (2.0.0)
- **Type Hints**: Enhanced type annotations with Union types for optional cost fields
- **Error Handling**: Improved validation for cost-related inputs
- **Code Organization**: Better separation of cost-related functionality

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

### Technical
- **Database Schema**: Well-structured relational design
- **Code Quality**: Clean, documented Python code
- **Cross-platform**: Works on Windows, macOS, and Linux
- **Dependencies**: Uses only Python standard library