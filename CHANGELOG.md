# Changelog

All notable changes to the 3D Printing Filament Tracker.

## [3.0.9] - 2025-11-28

### Removed
- **Redundant Menu Options**: Removed unused Search and Inventory Summary buttons
  - Eliminated Search action from View menu and toolbar
  - Removed Inventory Summary action from View menu and toolbar
  - Cleaned up unused member variables and signal connections
  - Streamlined interface to focus on essential functionality

### Enhanced
- **Cleaner User Interface**: Simplified menu and toolbar structure
  - Reduced visual clutter by removing duplicate functionality
  - Maintained essential actions: Add, Edit, Delete, Refresh, Cost Analysis
  - Improved focus on tab-based navigation for specific features
  - More intuitive workflow with fewer redundant options

### Technical
- **Code Cleanup**: Removed unused QAction members and related code
  - Eliminated m_searchAction and m_inventoryAction from header
  - Removed signal connections and UI update logic
  - Cleaned up constructor initialization list
  - Simplified updateUI method

## [3.0.8] - 2025-11-28

### Fixed
- **Search Color Display Bug**: Fixed search results showing gray instead of hex colors
  - Added missing colorHex field to searchFilaments() database query
  - Updated field mapping to include colorHex in search results
  - Search now uses hex colors consistently with main display

### Removed
- **Redundant Search Tab**: Removed duplicate search functionality from GUI
  - Eliminated separate Search tab since main Filaments tab has integrated search
  - Streamlined interface from 5 tabs to 4 tabs (3 without Charts)
  - Cleaner user experience with focused functionality

### Enhanced
- **Real-time Search**: Added textChanged signal for immediate search results
  - Search now triggers as you type, not just on Enter key
  - Consistent color display in both initial load and search results
  - Improved user experience with instant feedback

### Technical
- **Database Query Fix**: Updated searchFilaments() with proper colorHex retrieval
  - Added f.color_hex to SELECT statement in search query
  - Fixed field mapping indices for all print settings parameters
  - Ensured data parity between initial load and search functionality

- **Code Cleanup**: Removed unused createSearchTab() method and related code
  - Eliminated redundant search interface components
  - Simplified tab management and initialization
  - Reduced codebase complexity

## [3.0.7] - 2025-11-28

### Fixed
- **Critical Inherit Settings Bug**: Fixed database query missing print settings
  - getFilamentById() method was not retrieving print settings data
  - Added proper JOIN with print_settings table in database query
  - Inherit settings feature now works completely as intended

### Enhanced
- **Complete Settings Inheritance**: All print parameters now properly inherited
  - Temperature settings (nozzle, bed) now transfer correctly
  - Print parameters (speed, layer height, infill) now work
  - Advanced settings (extrusion multiplier, scaling, retraction) functional
  - Cost information (weight, cost, currency) inheritance working
  - Settings notes are now properly transferred

### Technical
- **Database Query Fix**: Updated getFilamentById() with proper JOIN
  - Added LEFT JOIN with print_settings table
  - Fixed field mapping for all print settings parameters
  - Resolved issue where inheritance appeared to work but set no values
  - Enhanced error handling for missing print settings data

### Quality
- **Smart Value Inheritance**: Only inherits non-zero/empty values
  - Prevents overwriting "Not set" special values
  - Preserves user input while filling empty fields
  - Improved validation logic for better user experience

## [3.0.6] - 2025-11-28

### Added
- **Inherit Settings Feature**: Copy print settings from existing filaments
  - New "Inherit Settings" section in Add Filament dialog
  - Dropdown with all existing filaments (Brand - Color Type (ID) format)
  - One-click settings transfer for same-brand, different-color filaments
  - Intelligent inheritance that preserves user input

### Enhanced
- **User Experience**: Streamlined filament addition workflow
  - Reduces repetitive data entry for multiple filaments from same brand
  - Smart inheritance only fills empty basic info fields
  - Clear visual feedback with confirmation messages
  - Non-destructive settings transfer

### Features
- **Comprehensive Settings Transfer**: Copies all print parameters
  - Temperature settings (nozzle, bed)
  - Print parameters (speed, layer height, infill)
  - Advanced settings (extrusion multiplier, scaling, retraction)
  - Settings notes and documentation

- **Smart UI Behavior**: Intuitive interface design
  - Button only enabled when valid filament selected
  - Formatted dropdown display for easy identification
  - Help text explaining feature purpose
  - Integration with existing clear form functionality

### Technical
- **Database Integration**: Seamless filament data retrieval
  - Dynamic population of inheritable filaments
  - Error handling for invalid selections
  - Validation and user feedback systems

## [3.0.5] - 2025-11-28

### Fixed
- **Extrusion Multiplier Precision**: Increased decimal precision for fine-tuning
  - Updated from 2 to 3 decimal places (e.g., 0.94 → 0.945)
  - Adjusted step size from 0.01 to 0.001 for granular control
  - Enables precise extrusion settings for specialized filaments

### Enhanced
- **Print Settings Control**: Improved precision for critical print parameters
  - Better support for filament-specific extrusion requirements
  - Maintains existing range (0.1-2.0) for safety
  - No impact on existing database entries

## [3.0.4] - 2025-11-28

### Added
- **Python App Color Support**: Full color functionality in terminal application
  - Optional hex color input when adding filaments (e.g., #FF5733)
  - Smart color guessing from descriptive names (e.g., "Bloody Murder" → dark red)
  - Terminal color display using ANSI color codes
  - Complete ColorUtils class for color management

- **Database Compatibility**: Python app now fully compatible with Qt GUI database
  - Added support for new `color_hex` database field
  - Automatic database migration for existing installations
  - Backward compatibility with existing filament data
  - Seamless data sharing between terminal and GUI applications

### Enhanced
- **Color Recognition System**: Intelligent color name parsing
  - Recognizes 15+ color keyword patterns in descriptive names
  - Supports colors like "Bloody Murder", "Forest Green", "Ocean Blue"
  - Hex-to-ANSI conversion for terminal color display
  - Fallback to gray for unrecognized color names

- **User Experience**: Improved terminal interface with visual feedback
  - Color validation for hex input with error handling
  - Visual confirmation when hex colors are applied
  - Colored filament listings in search and display functions
  - Optional color input - doesn't break existing workflow

### Technical
- **ColorUtils Class**: Comprehensive color management system
  - Hex color validation and formatting
  - RGB to ANSI color conversion for terminal display
  - Smart color guessing from descriptive names
  - Terminal compatibility detection

- **Database Integration**: Enhanced database methods
  - Updated all CRUD operations to handle colorHex field
  - Modified search and listing functions for color support
  - Maintained full backward compatibility

### Files
- `filament_tracker.py`: Enhanced with color functionality
- `test_colors.py`: Comprehensive test suite for color features
- `demo_colors.py`: Demonstration script and usage guide

## [3.0.3] - 2025-11-28

### Fixed
- **Color Picker Independence**: Separated visual color from descriptive color names
  - Color picker now sets visual color independently without overriding descriptive names
  - Descriptive names like "Bloody Murder" are preserved when using color picker
  - Visual color and text name stored separately in database

- **Filament Type Field Override**: Fixed database field mapping issue
  - Resolved issue where color hex codes were overriding filament type field
  - Corrected field position mapping in database queries
  - Filament types now display correctly instead of hex codes

- **Main Screen Color Display**: Improved color swatch placement
  - Color swatches now appear only in the dedicated color column
  - Removed duplicate color swatches from filament type column
  - Clean, logical visual organization of color information

### Enhanced
- **Smart Color Loading**: Intelligent color handling for legacy and new data
  - New filaments: Stores hex color separately from descriptive name
  - Legacy filaments: Intelligently parses color names for visual representation
  - Seamless backward compatibility with existing filament data

- **Color Name Recognition**: Enhanced color name parsing
  - Recognizes color hints from descriptive names (e.g., "Bloody Murder" → dark red)
  - Supports 15+ color keyword patterns in descriptive names
  - Improved color guessing algorithm for better visual representation

### Database
- **New Field**: Added `color_hex` column to filaments table
  - Stores visual color independently from descriptive color name
  - Automatic database migration for existing installations
  - Enhanced data structure for better color management

### Technical
- **Refactored Color System**: Complete separation of visual and descriptive color data
- **Updated Database Schema**: Enhanced filament structure with independent color storage
- **Improved Dialog Logic**: Smarter color picker behavior with text preservation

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