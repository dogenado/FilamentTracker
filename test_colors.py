#!/usr/bin/env python3
"""
Test script for the new color functionality in Filament Tracker
"""

import os
import sys
import sqlite3

# Add current directory to path to import filament_tracker
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from filament_tracker import FilamentTracker, ColorUtils

def test_color_functionality():
    """Test the new color functionality."""
    
    # Use a test database
    test_db = "test_colors.db"
    
    # Remove existing test database
    if os.path.exists(test_db):
        os.remove(test_db)
    
    # Create tracker instance
    tracker = FilamentTracker(test_db)
    
    print("🧪 Testing Color Functionality")
    print("=" * 50)
    
    # Test 1: Add filament with custom hex color
    print("\n1. Adding filament with custom hex color...")
    filament_id1 = tracker.add_filament(
        brand="TestBrand",
        color="Bloody Murder", 
        filament_type="PLA",
        spool_count=1,
        color_hex="#8B0000"  # Dark red
    )
    
    # Test 2: Add filament without hex color (should guess from name)
    print("\n2. Adding filament without hex color (should guess from name)...")
    filament_id2 = tracker.add_filament(
        brand="TestBrand",
        color="Forest Green",
        filament_type="PETG",
        spool_count=2
    )
    
    # Test 3: Add filament with simple hex color
    print("\n3. Adding filament with simple hex color...")
    filament_id3 = tracker.add_filament(
        brand="TestBrand",
        color="Ocean Blue",
        filament_type="ABS",
        spool_count=1,
        color_hex="#4682B4"  # Steel blue
    )
    
    # List all filaments
    print("\n4. Listing all filaments with color display:")
    filaments = tracker.list_filaments()
    
    for filament in filaments:
        print(f"\n🆔 ID: {filament['id']}")
        
        # Display color with colorization
        color_display = filament['color']
        if filament.get('color_hex'):
            color_display = ColorUtils.colorize_text(filament['color'], filament['color_hex'])
        
        print(f"🏷️  {filament['brand']} - {color_display} ({filament['filament_type']})")
        print(f"📦 Spools: {filament['spool_count']}")
        print(f"🎨 Color Hex: {filament.get('color_hex', 'N/A')}")
    
    # Test search functionality
    print("\n5. Testing search functionality:")
    search_results = tracker.search_filaments("TestBrand")
    for filament in search_results:
        color_display = ColorUtils.colorize_text(filament['color'], filament.get('color_hex', '#808080'))
        print(f"Found: {filament['brand']} - {color_display}")
    
    # Test color utilities directly
    print("\n6. Testing color utilities:")
    test_colors = [
        ("Bloody Murder", "#8B0000"),
        ("Forest Green", "#228B22"), 
        ("Ocean Blue", "#4682B4"),
        ("Sunset Orange", "#FF8C00")
    ]
    
    for name, expected_hex in test_colors:
        guessed_hex = ColorUtils.guess_color_from_name(name)
        print(f"🎨 {name:15} → {guessed_hex} (expected: {expected_hex})")
        
        # Show colorized text
        colorized = ColorUtils.colorize_text(name, guessed_hex)
        print(f"   Display: {colorized}")
    
    # Cleanup
    print(f"\n✅ Tests completed! Test database: {test_db}")
    print("You can run 'python3 filament_tracker.py' and choose option 3 to see the colored output.")
    
    return test_db

if __name__ == "__main__":
    test_db = test_color_functionality()
    print(f"\n💡 To see the colors in action, run:")
    print(f"   python3 filament_tracker.py")
    print(f"   (Using database: {test_db})")
    print(f"   Then select option 3 to list filaments")