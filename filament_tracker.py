#!/usr/bin/env python3
"""
3D Printing Filament Tracker
A terminal-based application for tracking filament inventory and print settings.
"""

import sqlite3
import json
from datetime import datetime
from typing import Dict, List, Optional
import os

class FilamentTracker:
    def __init__(self, db_path: str = "filaments.db"):
        self.db_path = db_path
        self.init_database()
    
    def init_database(self):
        """Initialize the SQLite database with required tables."""
        conn = sqlite3.connect(self.db_path)
        cursor = conn.cursor()
        
        cursor.execute('''
            CREATE TABLE IF NOT EXISTS filaments (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                brand TEXT NOT NULL,
                color TEXT NOT NULL,
                filament_type TEXT NOT NULL,
                spool_count INTEGER DEFAULT 1,
                created_date TEXT DEFAULT CURRENT_TIMESTAMP,
                notes TEXT
            )
        ''')
        
        cursor.execute('''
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
        ''')
        
        conn.commit()
        conn.close()
    
    def add_filament(self, brand: str, color: str, filament_type: str, 
                    spool_count: int = 1, notes: str = "") -> Optional[int]:
        """Add a new filament to the database."""
        if not brand or not color or not filament_type:
            print("❌ Brand, color, and filament type are required!")
            return None
            
        conn = sqlite3.connect(self.db_path)
        cursor = conn.cursor()
        
        cursor.execute('''
            INSERT INTO filaments (brand, color, filament_type, spool_count, notes)
            VALUES (?, ?, ?, ?, ?)
        ''', (brand, color, filament_type, spool_count, notes))
        
        filament_id = cursor.lastrowid
        conn.commit()
        conn.close()
        
        print(f"✅ Added filament: {brand} {color} {filament_type} (ID: {filament_id})")
        return filament_id
    
    def add_print_settings(self, filament_id: int, **settings) -> None:
        """Add print settings for a specific filament."""
        conn = sqlite3.connect(self.db_path)
        cursor = conn.cursor()
        
        # Default values
        default_settings = {
            'nozzle_temp': None,
            'bed_temp': None,
            'print_speed': None,
            'layer_height': None,
            'infill_percentage': None,
            'extrusion_multiplier': 1.0,
            'scaling_x': 1.0,
            'scaling_y': 1.0,
            'scaling_z': 1.0,
            'retraction_distance': None,
            'retraction_speed': None,
            'notes': ""
        }
        
        # Update with provided settings
        default_settings.update(settings)
        
        cursor.execute('''
            INSERT INTO print_settings (
                filament_id, nozzle_temp, bed_temp, print_speed, layer_height,
                infill_percentage, extrusion_multiplier, scaling_x, scaling_y,
                scaling_z, retraction_distance, retraction_speed, notes
            ) VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
        ''', (filament_id, default_settings['nozzle_temp'], 
              default_settings['bed_temp'], default_settings['print_speed'],
              default_settings['layer_height'], default_settings['infill_percentage'],
              default_settings['extrusion_multiplier'], default_settings['scaling_x'],
              default_settings['scaling_y'], default_settings['scaling_z'],
              default_settings['retraction_distance'], default_settings['retraction_speed'],
              default_settings['notes']))
        
        conn.commit()
        conn.close()
        print(f"✅ Added print settings for filament ID: {filament_id}")
    
    def list_filaments(self) -> List[Dict]:
        """List all filaments with their print settings."""
        conn = sqlite3.connect(self.db_path)
        cursor = conn.cursor()
        
        cursor.execute('''
            SELECT f.id, f.brand, f.color, f.filament_type, f.spool_count, 
                   f.notes, f.created_date,
                   ps.nozzle_temp, ps.bed_temp, ps.print_speed, ps.layer_height,
                   ps.infill_percentage, ps.extrusion_multiplier, ps.scaling_x,
                   ps.scaling_y, ps.scaling_z, ps.retraction_distance, ps.retraction_speed
            FROM filaments f
            LEFT JOIN print_settings ps ON f.id = ps.filament_id
            ORDER BY f.brand, f.color
        ''')
        
        columns = [description[0] for description in cursor.description]
        results = []
        
        for row in cursor.fetchall():
            filament_data = dict(zip(columns, row))
            results.append(filament_data)
        
        conn.close()
        return results
    
    def search_filaments(self, search_term: str) -> List[Dict]:
        """Search filaments by brand, color, or type."""
        conn = sqlite3.connect(self.db_path)
        cursor = conn.cursor()
        
        search_pattern = f"%{search_term}%"
        cursor.execute('''
            SELECT f.id, f.brand, f.color, f.filament_type, f.spool_count,
                   f.notes, f.created_date,
                   ps.nozzle_temp, ps.bed_temp, ps.print_speed, ps.layer_height,
                   ps.infill_percentage, ps.extrusion_multiplier, ps.scaling_x,
                   ps.scaling_y, ps.scaling_z, ps.retraction_distance, ps.retraction_speed
            FROM filaments f
            LEFT JOIN print_settings ps ON f.id = ps.filament_id
            WHERE f.brand LIKE ? OR f.color LIKE ? OR f.filament_type LIKE ?
            ORDER BY f.brand, f.color
        ''', (search_pattern, search_pattern, search_pattern))
        
        columns = [description[0] for description in cursor.description]
        results = []
        
        for row in cursor.fetchall():
            filament_data = dict(zip(columns, row))
            results.append(filament_data)
        
        conn.close()
        return results
    
    def update_spool_count(self, filament_id: int, new_count: int) -> None:
        """Update the spool count for a filament."""
        conn = sqlite3.connect(self.db_path)
        cursor = conn.cursor()
        
        cursor.execute('''
            UPDATE filaments SET spool_count = ? WHERE id = ?
        ''', (new_count, filament_id))
        
        conn.commit()
        conn.close()
        print(f"✅ Updated spool count for filament ID {filament_id} to {new_count}")
    
    def delete_filament(self, filament_id: int) -> None:
        """Delete a filament and its associated print settings."""
        conn = sqlite3.connect(self.db_path)
        cursor = conn.cursor()
        
        # Delete print settings first (due to foreign key constraint)
        cursor.execute('DELETE FROM print_settings WHERE filament_id = ?', (filament_id,))
        # Then delete the filament
        cursor.execute('DELETE FROM filaments WHERE id = ?', (filament_id,))
        
        conn.commit()
        conn.close()
        print(f"✅ Deleted filament ID {filament_id} and its print settings")
    
    def get_inventory_summary(self) -> Dict:
        """Get a summary of the filament inventory."""
        conn = sqlite3.connect(self.db_path)
        cursor = conn.cursor()
        
        # Total spools
        cursor.execute('SELECT SUM(spool_count) FROM filaments')
        total_spools = cursor.fetchone()[0] or 0
        
        # Count by filament type
        cursor.execute('''
            SELECT filament_type, SUM(spool_count)
            FROM filaments
            GROUP BY filament_type
        ''')
        type_summary = {row[0]: row[1] for row in cursor.fetchall()}
        
        # Count by brand
        cursor.execute('''
            SELECT brand, SUM(spool_count)
            FROM filaments
            GROUP BY brand
        ''')
        brand_summary = {row[0]: row[1] for row in cursor.fetchall()}
        
        conn.close()
        
        return {
            'total_spools': total_spools,
            'total_types': len(type_summary),
            'total_brands': len(brand_summary),
            'by_type': type_summary,
            'by_brand': brand_summary
        }


class FilamentCLI:
    def __init__(self):
        self.tracker = FilamentTracker()
    
    def print_header(self):
        """Print application header."""
        print("=" * 60)
        print("🧵 3D PRINTING FILAMENT TRACKER")
        print("=" * 60)
    
    def print_menu(self):
        """Print the main menu."""
        print("\n📋 MAIN MENU:")
        print("1. Add new filament")
        print("2. Add print settings for existing filament")
        print("3. List all filaments")
        print("4. Search filaments")
        print("5. Update spool count")
        print("6. Delete filament")
        print("7. Inventory summary")
        print("8. Export data")
        print("9. Import data")
        print("0. Exit")
        print("-" * 40)
    
    def get_filament_input(self) -> tuple:
        """Get filament information from user."""
        print("\n📝 FILAMENT INFORMATION:")
        brand = input("Brand: ").strip()
        color = input("Color: ").strip()
        filament_type = input("Filament type (PLA, ABS, PETG, etc.): ").strip()
        
        while True:
            try:
                spool_count = int(input("Number of spools (default 1): ") or "1")
                break
            except ValueError:
                print("❌ Please enter a valid number for spool count.")
        
        notes = input("Notes (optional): ").strip()
        
        return brand, color, filament_type, spool_count, notes
    
    def get_print_settings_input(self) -> dict:
        """Get print settings from user."""
        print("\n⚙️  PRINT SETTINGS:")
        settings = {}
        
        try:
            settings['nozzle_temp'] = int(input("Nozzle temperature (°C): ") or "0") or None
        except ValueError:
            settings['nozzle_temp'] = None
        
        try:
            settings['bed_temp'] = int(input("Bed temperature (°C): ") or "0") or None
        except ValueError:
            settings['bed_temp'] = None
        
        try:
            settings['print_speed'] = int(input("Print speed (mm/s): ") or "0") or None
        except ValueError:
            settings['print_speed'] = None
        
        try:
            settings['layer_height'] = float(input("Layer height (mm): ") or "0") or None
        except ValueError:
            settings['layer_height'] = None
        
        try:
            settings['infill_percentage'] = int(input("Infill percentage (%): ") or "0") or None
        except ValueError:
            settings['infill_percentage'] = None
        
        try:
            settings['extrusion_multiplier'] = float(input("Extrusion multiplier (default 1.0): ") or "1.0")
        except ValueError:
            settings['extrusion_multiplier'] = 1.0
        
        print("\n🔧 SCALING FACTORS:")
        try:
            settings['scaling_x'] = float(input("X-axis scaling (default 1.0): ") or "1.0")
        except ValueError:
            settings['scaling_x'] = 1.0
        
        try:
            settings['scaling_y'] = float(input("Y-axis scaling (default 1.0): ") or "1.0")
        except ValueError:
            settings['scaling_y'] = 1.0
        
        try:
            settings['scaling_z'] = float(input("Z-axis scaling (default 1.0): ") or "1.0")
        except ValueError:
            settings['scaling_z'] = 1.0
        
        print("\n↩️  RETRACTION SETTINGS:")
        try:
            settings['retraction_distance'] = float(input("Retraction distance (mm): ") or "0") or None
        except ValueError:
            settings['retraction_distance'] = None
        
        try:
            settings['retraction_speed'] = int(input("Retraction speed (mm/s): ") or "0") or None
        except ValueError:
            settings['retraction_speed'] = None
        
        settings['notes'] = input("Settings notes (optional): ").strip()
        
        return settings
    
    def display_filament(self, filament: Dict):
        """Display a single filament with its settings."""
        print(f"\n🆔 ID: {filament['id']}")
        print(f"🏷️  {filament['brand']} - {filament['color']} ({filament['filament_type']})")
        print(f"📦 Spools: {filament['spool_count']}")
        print(f"📅 Added: {filament['created_date']}")
        
        if filament['notes']:
            print(f"📝 Notes: {filament['notes']}")
        
        if filament['nozzle_temp']:
            print(f"\n🌡️  TEMPERATURES:")
            print(f"   Nozzle: {filament['nozzle_temp']}°C")
            print(f"   Bed: {filament['bed_temp']}°C")
        
        if filament['print_speed']:
            print(f"\n⚡ PRINT SETTINGS:")
            print(f"   Speed: {filament['print_speed']} mm/s")
            print(f"   Layer height: {filament['layer_height']} mm")
            print(f"   Infill: {filament['infill_percentage']}%")
        
        if filament['extrusion_multiplier'] != 1.0:
            print(f"   Extrusion multiplier: {filament['extrusion_multiplier']}")
        
        if filament['scaling_x'] != 1.0 or filament['scaling_y'] != 1.0 or filament['scaling_z'] != 1.0:
            print(f"\n📏 SCALING:")
            print(f"   X: {filament['scaling_x']}")
            print(f"   Y: {filament['scaling_y']}")
            print(f"   Z: {filament['scaling_z']}")
        
        if filament['retraction_distance']:
            print(f"\n↩️  RETRACTION:")
            print(f"   Distance: {filament['retraction_distance']} mm")
            print(f"   Speed: {filament['retraction_speed']} mm/s")
        
        print("-" * 40)
    
    def display_inventory_summary(self, summary: Dict):
        """Display inventory summary."""
        print("\n📊 INVENTORY SUMMARY")
        print("=" * 30)
        print(f"Total Spools: {summary['total_spools']}")
        print(f"Total Types: {summary['total_types']}")
        print(f"Total Brands: {summary['total_brands']}")
        
        if summary['by_type']:
            print(f"\n📋 BY TYPE:")
            for filament_type, count in summary['by_type'].items():
                print(f"   {filament_type}: {count} spools")
        
        if summary['by_brand']:
            print(f"\n🏭 BY BRAND:")
            for brand, count in summary['by_brand'].items():
                print(f"   {brand}: {count} spools")
    
    def export_data(self):
        """Export all data to JSON file."""
        filaments = self.tracker.list_filaments()
        export_data = {
            'export_date': datetime.now().isoformat(),
            'filaments': filaments
        }
        
        filename = f"filament_export_{datetime.now().strftime('%Y%m%d_%H%M%S')}.json"
        
        with open(filename, 'w') as f:
            json.dump(export_data, f, indent=2)
        
        print(f"✅ Data exported to {filename}")
    
    def import_data(self):
        """Import data from JSON file."""
        filename = input("Enter JSON filename to import: ").strip()
        
        try:
            with open(filename, 'r') as f:
                import_data = json.load(f)
            
            if 'filaments' in import_data:
                for filament in import_data['filaments']:
                    # Add filament (without ID)
                    brand = filament['brand']
                    color = filament['color']
                    filament_type = filament['filament_type']
                    spool_count = filament['spool_count']
                    notes = filament.get('notes', '')
                    
                    filament_id = self.tracker.add_filament(
                        brand, color, filament_type, spool_count, notes
                    )
                    
                    # Add print settings if they exist and filament was added successfully
                    if filament_id is not None:
                        settings = {
                            'nozzle_temp': filament.get('nozzle_temp'),
                            'bed_temp': filament.get('bed_temp'),
                            'print_speed': filament.get('print_speed'),
                            'layer_height': filament.get('layer_height'),
                            'infill_percentage': filament.get('infill_percentage'),
                            'extrusion_multiplier': filament.get('extrusion_multiplier', 1.0),
                            'scaling_x': filament.get('scaling_x', 1.0),
                            'scaling_y': filament.get('scaling_y', 1.0),
                            'scaling_z': filament.get('scaling_z', 1.0),
                            'retraction_distance': filament.get('retraction_distance'),
                            'retraction_speed': filament.get('retraction_speed'),
                            'notes': filament.get('notes', '')
                        }
                        
                        self.tracker.add_print_settings(filament_id, **settings)
                
                print(f"✅ Imported {len(import_data['filaments'])} filaments from {filename}")
            else:
                print("❌ Invalid import file format")
        
        except FileNotFoundError:
            print(f"❌ File {filename} not found")
        except json.JSONDecodeError:
            print("❌ Invalid JSON file format")
        except Exception as e:
            print(f"❌ Error importing data: {e}")
    
    def run(self):
        """Run the main application loop."""
        self.print_header()
        
        while True:
            self.print_menu()
            choice = input("Select option (0-9): ").strip()
            
            if choice == '0':
                print("👋 Goodbye!")
                break
            
            elif choice == '1':
                # Add new filament
                try:
                    brand, color, filament_type, spool_count, notes = self.get_filament_input()
                    filament_id = self.tracker.add_filament(
                        brand, color, filament_type, spool_count, notes
                    )
                    
                    # Ask if user wants to add print settings
                    if filament_id is not None:
                        add_settings = input("\nAdd print settings now? (y/n): ").strip().lower()
                        if add_settings == 'y':
                            settings = self.get_print_settings_input()
                            self.tracker.add_print_settings(filament_id, **settings)
                    else:
                        print("❌ Brand, color, and filament type are required!")
                except KeyboardInterrupt:
                    print("\n❌ Operation cancelled")
            
            elif choice == '2':
                # Add print settings for existing filament
                try:
                    filaments = self.tracker.list_filaments()
                    if not filaments:
                        print("❌ No filaments found. Add some first!")
                        continue
                    
                    print("\n📋 AVAILABLE FILAMENTS:")
                    for f in filaments:
                        print(f"{f['id']}: {f['brand']} {f['color']} ({f['filament_type']})")
                    
                    filament_id = int(input("\nEnter filament ID: "))
                    settings = self.get_print_settings_input()
                    self.tracker.add_print_settings(filament_id, **settings)
                
                except ValueError:
                    print("❌ Please enter a valid filament ID")
                except KeyboardInterrupt:
                    print("\n❌ Operation cancelled")
            
            elif choice == '3':
                # List all filaments
                filaments = self.tracker.list_filaments()
                if not filaments:
                    print("❌ No filaments found.")
                else:
                    print(f"\n📋 ALL FILAMENTS ({len(filaments)} found)")
                    for filament in filaments:
                        self.display_filament(filament)
            
            elif choice == '4':
                # Search filaments
                search_term = input("Enter search term (brand, color, or type): ").strip()
                if search_term:
                    results = self.tracker.search_filaments(search_term)
                    if results:
                        print(f"\n🔍 SEARCH RESULTS ({len(results)} found)")
                        for filament in results:
                            self.display_filament(filament)
                    else:
                        print(f"❌ No filaments found matching '{search_term}'")
            
            elif choice == '5':
                # Update spool count
                try:
                    filament_id = int(input("Enter filament ID: "))
                    new_count = int(input("Enter new spool count: "))
                    if new_count >= 0:
                        self.tracker.update_spool_count(filament_id, new_count)
                    else:
                        print("❌ Spool count cannot be negative!")
                except ValueError:
                    print("❌ Please enter valid numbers")
                except KeyboardInterrupt:
                    print("\n❌ Operation cancelled")
            
            elif choice == '6':
                # Delete filament
                try:
                    filament_id = int(input("Enter filament ID to delete: "))
                    confirm = input("Are you sure? This will delete all associated settings (y/n): ")
                    if confirm.lower() == 'y':
                        self.tracker.delete_filament(filament_id)
                except ValueError:
                    print("❌ Please enter a valid filament ID")
                except KeyboardInterrupt:
                    print("\n❌ Operation cancelled")
            
            elif choice == '7':
                # Inventory summary
                summary = self.tracker.get_inventory_summary()
                self.display_inventory_summary(summary)
            
            elif choice == '8':
                # Export data
                self.export_data()
            
            elif choice == '9':
                # Import data
                self.import_data()
            
            else:
                print("❌ Invalid option. Please select 0-9.")
            
            input("\nPress Enter to continue...")


def main():
    """Main entry point."""
    cli = FilamentCLI()
    cli.run()


if __name__ == "__main__":
    main()