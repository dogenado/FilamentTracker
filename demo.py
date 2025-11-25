#!/usr/bin/env python3
"""
Demo script for the Filament Tracker application.
This script demonstrates the key features without requiring user input.
"""

from filament_tracker import FilamentTracker

def demo_filament_tracker():
    """Run a demonstration of the filament tracker features."""
    print("🧵 3D PRINTING FILAMENT TRACKER - DEMO")
    print("=" * 50)
    
    # Initialize tracker (uses demo database)
    tracker = FilamentTracker("demo_filaments.db")
    
    # Add sample filaments
    print("\n📦 Adding sample filaments...")
    
    # Filament 1: Premium PLA
    filament1_id = tracker.add_filament(
        brand="Prusa",
        color="Galaxy Black",
        filament_type="PLA",
        spool_count=3,
        spool_weight=1000,  # 1kg spool
        spool_cost=29.99,
        currency="USD",
        notes="Premium quality, excellent for detailed prints"
    )
    
    # Add print settings for filament 1
    if filament1_id is not None:
        tracker.add_print_settings(
            filament_id=filament1_id,
            nozzle_temp=200,
            bed_temp=60,
            print_speed=50,
            layer_height=0.2,
            infill_percentage=20,
            extrusion_multiplier=0.95,
            scaling_x=1.02,
            scaling_y=1.02,
            scaling_z=1.0,
            retraction_distance=6.0,
            retraction_speed=40,
            notes="Perfect for miniatures and detailed models"
        )
    
    # Filament 2: Budget PLA
    filament2_id = tracker.add_filament(
        brand="eSUN",
        color="White",
        filament_type="PLA",
        spool_count=2,
        spool_weight=1000,  # 1kg spool
        spool_cost=22.99,
        currency="USD",
        notes="Good value, reliable for general purpose printing"
    )
    
    # Add print settings for filament 2
    if filament2_id is not None:
        tracker.add_print_settings(
            filament_id=filament2_id,
            nozzle_temp=205,
            bed_temp=50,
            print_speed=60,
            layer_height=0.3,
            infill_percentage=15,
            retraction_distance=5.0,
            retraction_speed=35
        )
    
    # Filament 3: PETG
    filament3_id = tracker.add_filament(
        brand="Hatchbox",
        color="Clear",
        filament_type="PETG",
        spool_count=1,
        spool_weight=1000,  # 1kg spool
        spool_cost=34.99,
        currency="USD",
        notes="Great for functional parts, chemical resistant"
    )
    
    # Add print settings for filament 3
    if filament3_id is not None:
        tracker.add_print_settings(
            filament_id=filament3_id,
            nozzle_temp=240,
            bed_temp=80,
            print_speed=45,
            layer_height=0.25,
            infill_percentage=25,
            extrusion_multiplier=1.05,
            retraction_distance=4.0,
            retraction_speed=30,
            notes="Requires enclosure, excellent layer adhesion"
        )
    
    # List all filaments
    print("\n📋 All filaments in database:")
    filaments = tracker.list_filaments()
    
    for filament in filaments:
        print(f"\n🆔 ID: {filament['id']}")
        print(f"🏷️  {filament['brand']} - {filament['color']} ({filament['filament_type']})")
        print(f"📦 Spools: {filament['spool_count']}")
        
        if filament['nozzle_temp']:
            print(f"🌡️  Nozzle: {filament['nozzle_temp']}°C, Bed: {filament['bed_temp']}°C")
            print(f"⚡ Speed: {filament['print_speed']} mm/s, Layer: {filament['layer_height']} mm")
            print(f"📏 Infill: {filament['infill_percentage']}%")
        
        if filament['extrusion_multiplier'] != 1.0:
            print(f"🔧 Extrusion multiplier: {filament['extrusion_multiplier']}")
        
        if filament['scaling_x'] != 1.0:
            print(f"📐 Scaling: X={filament['scaling_x']}, Y={filament['scaling_y']}, Z={filament['scaling_z']}")
        
        if filament['retraction_distance']:
            print(f"↩️  Retraction: {filament['retraction_distance']}mm @ {filament['retraction_speed']} mm/s")
        
        print("-" * 40)
    
    # Search demonstration
    print("\n🔍 Searching for 'PLA' filaments:")
    pla_filaments = tracker.search_filaments("PLA")
    for filament in pla_filaments:
        print(f"  • {filament['brand']} {filament['color']} ({filament['spool_count']} spools)")
    
    # Inventory summary
    print("\n📊 Inventory Summary:")
    summary = tracker.get_inventory_summary()
    print(f"Total Spools: {summary['total_spools']}")
    print(f"Total Types: {summary['total_types']}")
    print(f"Total Brands: {summary['total_brands']}")
    
    print("\nBy Type:")
    for filament_type, count in summary['by_type'].items():
        print(f"  • {filament_type}: {count} spools")
    
    print("\nBy Brand:")
    for brand, count in summary['by_brand'].items():
        print(f"  • {brand}: {count} spools")
    
    # Update spool count
    if filament2_id is not None:
        print(f"\n📦 Updating spool count for {filament2_id}...")
        tracker.update_spool_count(filament2_id, 5)
    
    # Final summary
    print("\n📊 Final Inventory Summary:")
    final_summary = tracker.get_inventory_summary()
    print(f"Total Spools: {final_summary['total_spools']}")
    
    # Cost analysis
    print("\n💰 Cost Analysis:")
    cost_analysis = tracker.get_cost_analysis()
    if cost_analysis['filaments_with_costs'] > 0:
        print(f"Total Inventory Value: ${cost_analysis['total_value']:.2f}")
        print(f"Total Weight: {cost_analysis['total_weight']:.0f}g")
        print(f"Average Cost per Gram: ${cost_analysis['average_cost_per_gram']:.4f}")
        
        if cost_analysis['cheapest_filament']:
            cheapest = cost_analysis['cheapest_filament']
            print(f"\n💚 CHEAPEST: {cheapest['brand']} {cheapest['color']} ({cheapest['filament_type']})")
            print(f"   Cost per gram: ${cheapest['cost_per_gram']:.4f}")
        
        if cost_analysis['most_expensive_filament']:
            expensive = cost_analysis['most_expensive_filament']
            print(f"\n💸 MOST EXPENSIVE: {expensive['brand']} {expensive['color']} ({expensive['filament_type']})")
            print(f"   Cost per gram: ${expensive['cost_per_gram']:.4f}")
    else:
        print("No cost information available.")
    
    print("\n✅ Demo completed! Database saved as 'demo_filaments.db'")
    print("💡 Run 'python3 filament_tracker.py' to use the interactive interface")

if __name__ == "__main__":
    demo_filament_tracker()