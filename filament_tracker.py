#!/usr/bin/env python3
"""
3D Printing Filament Tracker
A terminal-based application for tracking filament inventory and print settings.
"""

__version__ = "3.0.0"
__author__ = "Filament Tracker Contributors"

import sqlite3
import json
from datetime import datetime
from typing import Dict, List, Optional, Union
import os
import re
import sys

class ColorUtils:
    """Utility class for handling colors in terminal and hex formats."""
    
    # ANSI color codes for terminal
    ANSI_COLORS = {
        'black': '\033[30m',
        'red': '\033[31m',
        'green': '\033[32m',
        'yellow': '\033[33m',
        'blue': '\033[34m',
        'magenta': '\033[35m',
        'cyan': '\033[36m',
        'white': '\033[37m',
        'bright_black': '\033[90m',
        'bright_red': '\033[91m',
        'bright_green': '\033[92m',
        'bright_yellow': '\033[93m',
        'bright_blue': '\033[94m',
        'bright_magenta': '\033[95m',
        'bright_cyan': '\033[96m',
        'bright_white': '\033[97m',
        'reset': '\033[0m'
    }
    
    @staticmethod
    def hex_to_ansi(hex_color: str) -> str:
        """Convert hex color to closest ANSI color code."""
        if not hex_color or not hex_color.startswith('#'):
            return ColorUtils.ANSI_COLORS['reset']
        
        # Remove # if present
        hex_color = hex_color.lstrip('#')
        
        if len(hex_color) != 6:
            return ColorUtils.ANSI_COLORS['reset']
        
        try:
            # Convert hex to RGB
            r = int(hex_color[0:2], 16)
            g = int(hex_color[2:4], 16)
            b = int(hex_color[4:6], 16)
            
            # Find closest ANSI color
            return ColorUtils._rgb_to_ansi(r, g, b)
        except ValueError:
            return ColorUtils.ANSI_COLORS['reset']
    
    @staticmethod
    def _rgb_to_ansi(r: int, g: int, b: int) -> str:
        """Convert RGB values to closest ANSI color."""
        # Simple color matching - you can make this more sophisticated
        if r < 50 and g < 50 and b < 50:
            return ColorUtils.ANSI_COLORS['black']
        elif r > 200 and g < 100 and b < 100:
            return ColorUtils.ANSI_COLORS['red']
        elif r < 100 and g > 200 and b < 100:
            return ColorUtils.ANSI_COLORS['green']
        elif r > 200 and g > 200 and b < 100:
            return ColorUtils.ANSI_COLORS['yellow']
        elif r < 100 and g < 100 and b > 200:
            return ColorUtils.ANSI_COLORS['blue']
        elif r > 200 and g < 100 and b > 200:
            return ColorUtils.ANSI_COLORS['magenta']
        elif r < 100 and g > 200 and b > 200:
            return ColorUtils.ANSI_COLORS['cyan']
        elif r > 200 and g > 200 and b > 200:
            return ColorUtils.ANSI_COLORS['white']
        elif r > 150 and g < 100 and b < 100:
            return ColorUtils.ANSI_COLORS['bright_red']
        elif r < 100 and g > 150 and b < 100:
            return ColorUtils.ANSI_COLORS['bright_green']
        elif r > 150 and g > 150 and b < 100:
            return ColorUtils.ANSI_COLORS['bright_yellow']
        elif r < 100 and g < 100 and b > 150:
            return ColorUtils.ANSI_COLORS['bright_blue']
        else:
            return ColorUtils.ANSI_COLORS['reset']
    
    @staticmethod
    def colorize_text(text: str, hex_color: str) -> str:
        """Apply color to text using hex color."""
        if not hex_color or not sys.stdout.isatty():
            return text
        
        ansi_color = ColorUtils.hex_to_ansi(hex_color)
        return f"{ansi_color}{text}{ColorUtils.ANSI_COLORS['reset']}"
    
    @staticmethod
    def is_valid_hex(hex_color: str) -> bool:
        """Check if string is a valid hex color."""
        if not hex_color:
            return False
        hex_color = hex_color.lstrip('#')
        return bool(re.match(r'^[0-9A-Fa-f]{6}$', hex_color))
    
    @staticmethod
    def guess_color_from_name(color_name: str) -> str:
        """Guess hex color from descriptive color name."""
        if not color_name:
            return "#808080"  # Default gray
        
        lower_name = color_name.lower()
        
        # Color name patterns
        if any(word in lower_name for word in ['red', 'blood', 'crimson', 'ruby', 'fire']):
            return "#8B0000"  # Dark red
        elif any(word in lower_name for word in ['orange', 'ambrosia', 'sunset', 'gold']):
            return "#FF8C00"  # Dark orange
        elif any(word in lower_name for word in ['yellow', 'sun', 'lemon']):
            return "#FFD700"  # Gold
        elif any(word in lower_name for word in ['green', 'forest', 'emerald', 'lime']):
            return "#228B22"  # Forest green
        elif any(word in lower_name for word in ['blue', 'ocean', 'sky', 'navy']):
            return "#4682B4"  # Steel blue
        elif any(word in lower_name for word in ['purple', 'violet', 'lavender', 'amethyst']):
            return "#9370DB"  # Medium purple
        elif any(word in lower_name for word in ['pink', 'rose', 'magenta', 'fuchsia']):
            return "#FFB6C1"  # Light pink
        elif any(word in lower_name for word in ['black', 'dark', 'midnight', 'shadow']):
            return "#323232"  # Dark gray
        elif any(word in lower_name for word in ['white', 'snow', 'ivory', 'pearl']):
            return "#F5F5F5"  # Off-white
        elif any(word in lower_name for word in ['gray', 'grey', 'silver', 'stone']):
            return "#808080"  # Gray
        elif any(word in lower_name for word in ['brown', 'coffee', 'chocolate', 'bronze']):
            return "#8B4513"  # Saddle brown
        elif any(word in lower_name for word in ['clear', 'transparent', 'crystal']):
            return "#C0C0C0"  # Silver (for clear)
        else:
            return "#808080"  # Default gray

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
                spool_weight REAL,
                spool_cost REAL,
                currency TEXT DEFAULT 'USD',
                created_date TEXT DEFAULT CURRENT_TIMESTAMP,
                notes TEXT
            )
        ''')
        
        # Check if cost columns exist and add them if they don't
        cursor.execute("PRAGMA table_info(filaments)")
        columns = [column[1] for column in cursor.fetchall()]
        
        if 'spool_weight' not in columns:
            cursor.execute("ALTER TABLE filaments ADD COLUMN spool_weight REAL")
        
        if 'spool_cost' not in columns:
            cursor.execute("ALTER TABLE filaments ADD COLUMN spool_cost REAL")
        
        if 'currency' not in columns:
            cursor.execute("ALTER TABLE filaments ADD COLUMN currency TEXT DEFAULT 'USD'")
        
        if 'color_hex' not in columns:
            cursor.execute("ALTER TABLE filaments ADD COLUMN color_hex TEXT")
        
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
                    spool_count: int = 1, spool_weight: Union[float, None] = None, 
                    spool_cost: Union[float, None] = None, currency: str = "USD", 
                    notes: str = "", color_hex: Union[str, None] = None) -> Optional[int]:
        """Add a new filament to the database."""
        if not brand or not color or not filament_type:
            print("❌ Brand, color, and filament type are required!")
            return None
        
        # Determine hex color
        if color_hex and ColorUtils.is_valid_hex(color_hex):
            hex_color = color_hex
        else:
            hex_color = ColorUtils.guess_color_from_name(color)
            
        conn = sqlite3.connect(self.db_path)
        cursor = conn.cursor()
        
        cursor.execute('''
            INSERT INTO filaments (brand, color, color_hex, filament_type, spool_count, spool_weight, spool_cost, currency, notes)
            VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?)
        ''', (brand, color, hex_color, filament_type, spool_count, spool_weight, spool_cost, currency, notes))
        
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
            SELECT f.id, f.brand, f.color, f.color_hex, f.filament_type, f.spool_count, 
                   f.spool_weight, f.spool_cost, f.currency, f.notes, f.created_date,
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
            SELECT f.id, f.brand, f.color, f.color_hex, f.filament_type, f.spool_count,
                   f.spool_weight, f.spool_cost, f.currency, f.notes, f.created_date,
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
    
    def update_cost_info(self, filament_id: int, spool_weight: Union[float, None] = None, 
                        spool_cost: Union[float, None] = None, currency: str = "USD") -> None:
        """Update cost information for a filament."""
        conn = sqlite3.connect(self.db_path)
        cursor = conn.cursor()
        
        cursor.execute('''
            UPDATE filaments SET spool_weight = ?, spool_cost = ?, currency = ? WHERE id = ?
        ''', (spool_weight, spool_cost, currency, filament_id))
        
        conn.commit()
        conn.close()
        print(f"✅ Updated cost information for filament ID {filament_id}")
    
    def calculate_cost_per_gram(self, filament_id: int) -> Optional[float]:
        """Calculate cost per gram for a specific filament."""
        conn = sqlite3.connect(self.db_path)
        cursor = conn.cursor()
        
        cursor.execute('''
            SELECT spool_weight, spool_cost FROM filaments WHERE id = ?
        ''', (filament_id,))
        
        result = cursor.fetchone()
        conn.close()
        
        if result and result[0] and result[1] and result[0] > 0:
            return result[1] / result[0]
        return None
    
    def get_cost_analysis(self) -> Dict:
        """Get cost analysis across all filaments."""
        conn = sqlite3.connect(self.db_path)
        cursor = conn.cursor()
        
        cursor.execute('''
            SELECT id, brand, color, filament_type, spool_weight, spool_cost, currency, spool_count
            FROM filaments
            WHERE spool_weight IS NOT NULL AND spool_cost IS NOT NULL AND spool_weight > 0
        ''')
        
        filaments_with_costs = cursor.fetchall()
        conn.close()
        
        if not filaments_with_costs:
            return {
                'total_value': 0,
                'total_weight': 0,
                'average_cost_per_gram': 0,
                'cheapest_filament': None,
                'most_expensive_filament': None,
                'filaments_with_costs': 0
            }
        
        cost_per_gram_data = []
        total_value = 0
        total_weight = 0
        
        for filament in filaments_with_costs:
            filament_id, brand, color, filament_type, weight, cost, currency, count = filament
            cost_per_gram = cost / weight
            total_value += cost * count
            total_weight += weight * count
            
            cost_per_gram_data.append({
                'id': filament_id,
                'brand': brand,
                'color': color,
                'filament_type': filament_type,
                'cost_per_gram': cost_per_gram,
                'spool_cost': cost,
                'spool_weight': weight,
                'currency': currency,
                'spool_count': count
            })
        
        # Sort by cost per gram
        cost_per_gram_data.sort(key=lambda x: x['cost_per_gram'])
        
        return {
            'total_value': total_value,
            'total_weight': total_weight,
            'average_cost_per_gram': total_value / total_weight if total_weight > 0 else 0,
            'cheapest_filament': cost_per_gram_data[0] if cost_per_gram_data else None,
            'most_expensive_filament': cost_per_gram_data[-1] if cost_per_gram_data else None,
            'filaments_with_costs': len(cost_per_gram_data),
            'all_filaments': cost_per_gram_data
        }
    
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
        print(f"📦 Version: {__version__}")
        print("=" * 60)
    
    def print_menu(self):
        """Print the main menu."""
        print("\n📋 MAIN MENU:")
        print("1. Add new filament")
        print("2. Add print settings for existing filament")
        print("3. List all filaments")
        print("4. Search filaments")
        print("5. Update spool count")
        print("6. Update cost information")
        print("7. Cost analysis")
        print("8. Delete filament")
        print("9. Inventory summary")
        print("10. Export data")
        print("11. Import data")
        print("12. About/Version")
        print("0. Exit")
        print("-" * 40)
    
    def get_filament_input(self) -> tuple:
        """Get filament information from user."""
        print("\n📝 FILAMENT INFORMATION:")
        brand = input("Brand: ").strip()
        color = input("Color: ").strip()
        
        # Ask for hex color optionally
        hex_color = None
        if color:
            hex_input = input("Hex color (optional, e.g., #FF5733): ").strip()
            if hex_input and ColorUtils.is_valid_hex(hex_input):
                hex_color = hex_input
                print(f"✅ Will use hex color: {hex_color}")
            elif hex_input:
                print("⚠️  Invalid hex format, will guess color from name")
        
        filament_type = input("Filament type (PLA, ABS, PETG, etc.): ").strip()
        
        while True:
            try:
                spool_count = int(input("Number of spools (default 1): ") or "1")
                break
            except ValueError:
                print("❌ Please enter a valid number for spool count.")
        
        print("\n💰 COST INFORMATION (optional):")
        spool_weight = None
        spool_cost = None
        currency = "USD"
        
        try:
            weight_input = input("Spool weight in grams (e.g., 1000 for 1kg): ").strip()
            if weight_input:
                spool_weight = float(weight_input)
        except ValueError:
            print("❌ Invalid weight format. Skipping cost information.")
        
        try:
            cost_input = input("Spool cost (e.g., 29.99): ").strip()
            if cost_input:
                spool_cost = float(cost_input)
        except ValueError:
            print("❌ Invalid cost format. Skipping cost information.")
        
        if spool_weight is not None or spool_cost is not None:
            currency = input("Currency (default USD): ").strip() or "USD"
        
        notes = input("Notes (optional): ").strip()
        
        return brand, color, filament_type, spool_count, spool_weight, spool_cost, currency, notes, hex_color
    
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
        
        # Display color with colorization if available
        color_display = filament['color']
        if filament.get('color_hex'):
            color_display = ColorUtils.colorize_text(filament['color'], filament['color_hex'])
        
        print(f"🏷️  {filament['brand']} - {color_display} ({filament['filament_type']})")
        print(f"📦 Spools: {filament['spool_count']}")
        print(f"📅 Added: {filament['created_date']}")
        
        # Display cost information if available
        if filament['spool_weight'] or filament['spool_cost']:
            print(f"\n💰 COST INFORMATION:")
            if filament['spool_weight']:
                print(f"   Weight: {filament['spool_weight']}g")
            if filament['spool_cost']:
                print(f"   Cost: {filament['spool_cost']:.2f} {filament['currency']}")
            
            # Calculate and display cost per gram
            cost_per_gram = self.tracker.calculate_cost_per_gram(filament['id'])
            if cost_per_gram:
                print(f"   Cost per gram: {cost_per_gram:.4f} {filament['currency']}/g")
        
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
    
    def display_cost_analysis(self, analysis: Dict):
        """Display cost analysis."""
        print("\n💰 COST ANALYSIS")
        print("=" * 30)
        
        if analysis['filaments_with_costs'] == 0:
            print("❌ No filaments with cost information found.")
            print("💡 Add spool weight and cost to see cost analysis.")
            return
        
        print(f"Total Inventory Value: {analysis['total_value']:.2f} {analysis['all_filaments'][0]['currency'] if analysis['all_filaments'] else 'USD'}")
        print(f"Total Weight: {analysis['total_weight']:.0f}g")
        print(f"Average Cost per Gram: {analysis['average_cost_per_gram']:.4f}")
        print(f"Filaments with Cost Data: {analysis['filaments_with_costs']}")
        
        if analysis['cheapest_filament']:
            cheapest = analysis['cheapest_filament']
            print(f"\n💚 CHEAPEST: {cheapest['brand']} {cheapest['color']} ({cheapest['filament_type']})")
            print(f"   Cost per gram: {cheapest['cost_per_gram']:.4f} {cheapest['currency']}")
            print(f"   Spool: {cheapest['spool_weight']}g for {cheapest['spool_cost']:.2f} {cheapest['currency']}")
        
        if analysis['most_expensive_filament']:
            expensive = analysis['most_expensive_filament']
            print(f"\n💸 MOST EXPENSIVE: {expensive['brand']} {expensive['color']} ({expensive['filament_type']})")
            print(f"   Cost per gram: {expensive['cost_per_gram']:.4f} {expensive['currency']}")
            print(f"   Spool: {expensive['spool_weight']}g for {expensive['spool_cost']:.2f} {expensive['currency']}")
        
        print(f"\n📊 ALL FILAMENTS BY COST PER GRAM:")
        for filament in analysis['all_filaments']:
            print(f"   {filament['brand']} {filament['color']} ({filament['filament_type']}): "
                  f"{filament['cost_per_gram']:.4f} {filament['currency']}/g")
    
    def show_about(self):
        """Display about/version information."""
        print("\n📋 ABOUT 3D PRINTING FILAMENT TRACKER")
        print("=" * 45)
        print(f"Version: {__version__}")
        print("Author: Filament Tracker Contributors")
        print("\n📖 A comprehensive terminal-based application for tracking")
        print("3D printing filament inventory, print settings, and cost analysis.")
        print("\n✨ Features:")
        print("• Filament inventory management")
        print("• Print settings tracking")
        print("• Cost per gram calculations")
        print("• Cost analysis and comparisons")
        print("• Data export/import")
        print("• Search and organization")
        print("\n📄 License: The Unlicense (Public Domain)")
        print("📝 Changelog: See CHANGELOG.md for version history")
        print("\n💡 For support, see the error messages and ensure")
        print("you're using Python 3.6+ with standard library modules only.")
    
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
                    spool_weight = filament.get('spool_weight')
                    spool_cost = filament.get('spool_cost')
                    currency = filament.get('currency', 'USD')
                    notes = filament.get('notes', '')
                    
                    filament_id = self.tracker.add_filament(
                        brand, color, filament_type, spool_count, spool_weight, spool_cost, currency, notes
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
            choice = input("Select option (0-12): ").strip()
            
            if choice == '0':
                print("👋 Goodbye!")
                break
            
            elif choice == '1':
                # Add new filament
                try:
                    filament_data = self.get_filament_input()
                    brand, color, filament_type, spool_count, spool_weight, spool_cost, currency, notes, hex_color = filament_data
                    filament_id = self.tracker.add_filament(
                        brand, color, filament_type, spool_count, spool_weight, spool_cost, currency, notes, hex_color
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
                # Update cost information
                try:
                    filaments = self.tracker.list_filaments()
                    if not filaments:
                        print("❌ No filaments found. Add some first!")
                        continue
                    
                    print("\n📋 AVAILABLE FILAMENTS:")
                    for f in filaments:
                        print(f"{f['id']}: {f['brand']} {f['color']} ({f['filament_type']})")
                    
                    filament_id = int(input("\nEnter filament ID: "))
                    
                    print("\n💰 COST INFORMATION:")
                    spool_weight = None
                    spool_cost = None
                    currency = "USD"
                    
                    try:
                        weight_input = input("Spool weight in grams (e.g., 1000 for 1kg): ").strip()
                        if weight_input:
                            spool_weight = float(weight_input)
                    except ValueError:
                        print("❌ Invalid weight format.")
                    
                    try:
                        cost_input = input("Spool cost (e.g., 29.99): ").strip()
                        if cost_input:
                            spool_cost = float(cost_input)
                    except ValueError:
                        print("❌ Invalid cost format.")
                    
                    if spool_weight is not None or spool_cost is not None:
                        currency = input("Currency (default USD): ").strip() or "USD"
                    
                    self.tracker.update_cost_info(filament_id, spool_weight, spool_cost, currency)
                
                except ValueError:
                    print("❌ Please enter a valid filament ID")
                except KeyboardInterrupt:
                    print("\n❌ Operation cancelled")
            
            elif choice == '7':
                # Cost analysis
                cost_analysis = self.tracker.get_cost_analysis()
                self.display_cost_analysis(cost_analysis)
            
            elif choice == '8':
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
            
            elif choice == '9':
                # Inventory summary
                summary = self.tracker.get_inventory_summary()
                self.display_inventory_summary(summary)
            
            elif choice == '10':
                # Export data
                self.export_data()
            
            elif choice == '11':
                # Import data
                self.import_data()
            
            elif choice == '12':
                # About/Version
                self.show_about()
            
            else:
                print("❌ Invalid option. Please select 0-12.")
            
            input("\nPress Enter to continue...")


def main():
    """Main entry point."""
    cli = FilamentCLI()
    cli.run()


if __name__ == "__main__":
    main()