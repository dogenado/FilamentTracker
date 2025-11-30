#!/usr/bin/env python3
"""
Demo script showing the new color functionality in the Python Filament Tracker
"""

import os
import sys
import sqlite3

# Add current directory to path to import filament_tracker
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from filament_tracker import FilamentTracker, ColorUtils

def demo_color_features():
    """Demonstrate the new color features."""
    
    print("🎨 FILAMENT TRACKER COLOR FUNCTIONALITY DEMO")
    print("=" * 60)
    
    # Use the main database
    tracker = FilamentTracker("filaments.db")
    
    print("\n✅ FEATURES ADDED:")
    print("   • Database compatibility with Qt GUI app (color_hex field)")
    print("   • Optional hex color input when adding filaments")
    print("   • Smart color guessing from descriptive names")
    print("   • Terminal color display using ANSI codes")
    print("   • Backward compatibility with existing data")
    
    print("\n📝 HOW TO USE:")
    print("   1. Run 'python3 filament_tracker.py'")
    print("   2. Choose option 1 to add a new filament")
    print("   3. Enter color name (e.g., 'Bloody Murder')")
    print("   4. Optionally enter hex color (e.g., '#8B0000')")
    print("   5. Choose option 3 to list filaments and see colors!")
    
    print("\n🎨 COLOR GUESSING EXAMPLES:")
    examples = [
        "Bloody Murder → Dark Red",
        "Forest Green → Green", 
        "Ocean Blue → Blue",
        "Sunset Orange → Orange",
        "Midnight Black → Dark Gray",
        "Snow White → Off-white"
    ]
    
    for example in examples:
        name, color_desc = example.split(" → ")
        hex_color = ColorUtils.guess_color_from_name(name)
        if sys.stdout.isatty():
            colored_name = ColorUtils.colorize_text(name, hex_color)
            print(f"   • {colored_name:20} → {color_desc} ({hex_color})")
        else:
            print(f"   • {name:20} → {color_desc} ({hex_color})")
    
    print("\n📊 CURRENT FILAMENTS:")
    filaments = tracker.list_filaments()
    
    if filaments:
        for filament in filaments[:5]:  # Show first 5
            color_display = filament['color']
            if filament.get('color_hex') and sys.stdout.isatty():
                color_display = ColorUtils.colorize_text(filament['color'], filament['color_hex'])
            
            print(f"   • {filament['brand']:12} - {color_display:20} ({filament['filament_type']})")
            if filament.get('color_hex'):
                print(f"     Hex: {filament['color_hex']}")
    else:
        print("   No filaments found. Add some to test the color functionality!")
    
    print(f"\n💡 TIPS:")
    print(f"   • Colors work best in modern terminal applications")
    print(f"   • Hex colors override automatic color guessing")
    print(f"   • Custom color names are preserved (e.g., 'Bloody Murder')")
    print(f"   • Data is fully compatible with the Qt GUI application")
    
    print(f"\n🔧 TECHNICAL DETAILS:")
    print(f"   • Added 'color_hex' column to database")
    print(f"   • ANSI color codes for terminal display")
    print(f"   • Smart color name parsing")
    print(f"   • Backward compatible with existing filament data")

if __name__ == "__main__":
    demo_color_features()