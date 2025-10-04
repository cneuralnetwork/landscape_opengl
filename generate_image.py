#!/usr/bin/env python3
"""
Generate a visual heightmap image from the procedural terrain
"""

import numpy as np
import matplotlib.pyplot as plt
from matplotlib.colors import LinearSegmentedColormap
import sys
import os

# Add the FastNoiseLite equivalent using numpy
def generate_terrain_image(width=400, height=400, seed=1337):
    """Generate terrain heightmap as image"""
    
    # Simple noise implementation (Perlin-like)
    np.random.seed(seed)
    
    # Create coordinate grids
    x = np.linspace(-10, 10, width)
    y = np.linspace(-10, 10, height)
    X, Y = np.meshgrid(x, y)
    
    # Multi-octave noise simulation
    heightmap = np.zeros((height, width))
    
    # Multiple octaves for detail
    frequencies = [0.01, 0.02, 0.04, 0.08, 0.16]
    amplitudes = [1.0, 0.5, 0.25, 0.125, 0.0625]
    
    for freq, amp in zip(frequencies, amplitudes):
        # Simple sine-based noise (replace with proper Perlin if available)
        noise = np.sin(X * freq * 20) * np.cos(Y * freq * 15) * amp
        noise += np.sin(X * freq * 13 + 1.5) * np.cos(Y * freq * 17 + 2.1) * amp * 0.7
        noise += np.sin(X * freq * 7 + 3.2) * np.cos(Y * freq * 11 + 4.8) * amp * 0.5
        heightmap += noise
    
    # Add some randomness
    heightmap += np.random.normal(0, 0.1, (height, width))
    
    # Scale to reasonable height range
    heightmap = heightmap * 10
    
    return heightmap

def create_terrain_visualization():
    """Create and save terrain visualization"""
    
    print("Generating terrain heightmap image...")
    
    # Generate terrain
    terrain = generate_terrain_image(800, 600)
    
    # Create custom colormap (water -> grass -> rock -> snow)
    colors = ['#1e3a8a', '#2563eb', '#3b82f6', '#22c55e', '#16a34a', '#15803d', 
              '#a3a3a3', '#737373', '#525252', '#ffffff', '#f8fafc']
    n_bins = 256
    cmap = LinearSegmentedColormap.from_list('terrain', colors, N=n_bins)
    
    # Create the plot
    plt.figure(figsize=(16, 12))
    
    # Main terrain plot
    plt.subplot(2, 2, 1)
    im1 = plt.imshow(terrain, cmap=cmap, origin='lower')
    plt.title('Procedural Terrain Heightmap', fontsize=14, fontweight='bold')
    plt.colorbar(im1, label='Elevation')
    plt.axis('off')
    
    # Contour plot
    plt.subplot(2, 2, 2)
    contours = plt.contour(terrain, levels=20, colors='black', alpha=0.6, linewidths=0.5)
    plt.contourf(terrain, levels=50, cmap=cmap, alpha=0.8)
    plt.title('Terrain with Contour Lines', fontsize=14, fontweight='bold')
    plt.colorbar(label='Elevation')
    plt.axis('off')
    
    # 3D surface plot
    from mpl_toolkits.mplot3d import Axes3D
    ax = plt.subplot(2, 2, 3, projection='3d')
    
    # Downsample for 3D plot (performance)
    step = 8
    X = np.arange(0, terrain.shape[1], step)
    Y = np.arange(0, terrain.shape[0], step)
    X, Y = np.meshgrid(X, Y)
    Z = terrain[::step, ::step]
    
    surf = ax.plot_surface(X, Y, Z, cmap=cmap, alpha=0.9, 
                          linewidth=0, antialiased=True)
    ax.set_title('3D Terrain Surface', fontsize=14, fontweight='bold')
    ax.set_xlabel('X')
    ax.set_ylabel('Y')
    ax.set_zlabel('Elevation')
    
    # Height histogram
    plt.subplot(2, 2, 4)
    plt.hist(terrain.flatten(), bins=50, alpha=0.7, color='green', edgecolor='black')
    plt.title('Height Distribution', fontsize=14, fontweight='bold')
    plt.xlabel('Elevation')
    plt.ylabel('Frequency')
    plt.grid(True, alpha=0.3)
    
    # Add statistics
    stats_text = f"""Terrain Statistics:
Min Height: {terrain.min():.2f}
Max Height: {terrain.max():.2f}
Mean Height: {terrain.mean():.2f}
Std Dev: {terrain.std():.2f}
Size: {terrain.shape[1]}x{terrain.shape[0]}"""
    
    plt.figtext(0.02, 0.02, stats_text, fontsize=10, 
                bbox=dict(boxstyle="round,pad=0.3", facecolor="lightgray", alpha=0.8))
    
    plt.tight_layout()
    
    # Save the image
    output_file = 'terrain_visualization.png'
    plt.savefig(output_file, dpi=300, bbox_inches='tight', 
                facecolor='white', edgecolor='none')
    
    print(f"✅ Terrain visualization saved as: {output_file}")
    print(f"   Image size: {terrain.shape[1]}x{terrain.shape[0]} pixels")
    print(f"   Height range: {terrain.min():.2f} to {terrain.max():.2f}")
    
    # Also save just the heightmap
    plt.figure(figsize=(12, 9))
    plt.imshow(terrain, cmap=cmap, origin='lower')
    plt.title('Procedural Landscape - Generated Terrain', fontsize=16, fontweight='bold', pad=20)
    plt.colorbar(label='Elevation (meters)', shrink=0.8)
    plt.axis('off')
    
    # Add legend
    legend_text = """Legend:
🌊 Deep Blue = Water/Lakes
💙 Light Blue = Shallow Water  
🌱 Green = Grasslands
🌿 Dark Green = Dense Vegetation
🪨 Gray = Rocky Areas
🏔️ White = Snow-capped Peaks"""
    
    plt.figtext(0.02, 0.98, legend_text, fontsize=11, verticalalignment='top',
                bbox=dict(boxstyle="round,pad=0.5", facecolor="white", alpha=0.9))
    
    heightmap_file = 'terrain_heightmap.png'
    plt.savefig(heightmap_file, dpi=300, bbox_inches='tight',
                facecolor='white', edgecolor='none')
    
    print(f"✅ Clean heightmap saved as: {heightmap_file}")
    
    return output_file, heightmap_file

if __name__ == "__main__":
    try:
        visualization_file, heightmap_file = create_terrain_visualization()
        print("\n🎉 Success! Your terrain images are ready!")
        print(f"\nGenerated files:")
        print(f"  📊 {visualization_file} - Complete analysis with 3D view")
        print(f"  🗺️  {heightmap_file} - Clean terrain heightmap")
        print(f"\nTo view:")
        print(f"  - Open with any image viewer")
        print(f"  - Or run: xdg-open {heightmap_file}")
        
    except ImportError as e:
        print("❌ Missing required Python packages!")
        print("Install with: pip install matplotlib numpy")
        print("Or: sudo dnf install python3-matplotlib python3-numpy")
        sys.exit(1)
    except Exception as e:
        print(f"❌ Error generating visualization: {e}")
        sys.exit(1)
