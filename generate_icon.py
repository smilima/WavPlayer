#!/usr/bin/env python3
"""
Generate a DAW-themed icon for WavPlayer
Features: Waveform visualization with modern gradient colors
"""

from PIL import Image, ImageDraw
import math
import struct
import io

def create_icon(size):
    """Create a single icon at the specified size"""
    # Create image with transparent background
    img = Image.new('RGBA', (size, size), (0, 0, 0, 0))
    draw = ImageDraw.Draw(img)

    # Define colors - modern DAW theme (dark blue to teal gradient feel)
    bg_color = (25, 35, 50, 255)  # Dark blue-gray background
    wave_color = (64, 156, 255, 255)  # Bright blue for waveform
    accent_color = (100, 200, 255, 255)  # Light blue accent

    # Draw rounded rectangle background
    margin = size // 8
    corner_radius = size // 6
    draw.rounded_rectangle(
        [(margin, margin), (size - margin, size - margin)],
        radius=corner_radius,
        fill=bg_color
    )

    # Draw waveform
    wave_margin = size // 4
    wave_width = size - 2 * wave_margin
    wave_height = size - 2 * wave_margin
    center_y = size // 2

    # Create waveform points
    num_points = max(20, size // 4)
    points = []

    for i in range(num_points):
        x = wave_margin + (i * wave_width / (num_points - 1))

        # Create interesting waveform pattern
        # Mix of sine waves at different frequencies
        t = i / num_points * 4 * math.pi
        amplitude = math.sin(t) * 0.6 + math.sin(t * 2.3) * 0.25 + math.sin(t * 0.7) * 0.15

        # Scale to wave height
        y = center_y + amplitude * (wave_height / 3)
        points.append((x, y))

    # Draw waveform line (thicker for larger icons)
    line_width = max(2, size // 32)

    # Draw the waveform
    for i in range(len(points) - 1):
        draw.line([points[i], points[i + 1]], fill=wave_color, width=line_width)

    # Add dots at peak points for visual interest
    if size >= 48:
        dot_size = max(2, size // 40)
        for i, (x, y) in enumerate(points):
            if i % 3 == 0:  # Only some points
                draw.ellipse(
                    [(x - dot_size, y - dot_size), (x + dot_size, y + dot_size)],
                    fill=accent_color
                )

    # Draw center line for reference
    center_line_width = max(1, size // 64)
    draw.line(
        [(wave_margin, center_y), (size - wave_margin, center_y)],
        fill=(80, 90, 110, 128),
        width=center_line_width
    )

    return img

def create_ico_file(images, output_path):
    """
    Manually create an ICO file with multiple sizes.
    This works around Pillow's limitations with multi-size ICO files.
    """
    # ICO file structure:
    # - Header (6 bytes): reserved (2), type (2), count (2)
    # - Directory entries (16 bytes each): width, height, colors, reserved, planes, bpp, size, offset
    # - Image data: PNG-encoded images

    image_data = []

    # Convert each image to PNG format in memory
    for img in images:
        png_buffer = io.BytesIO()
        img.save(png_buffer, format='PNG')
        png_data = png_buffer.getvalue()
        image_data.append(png_data)

    # Calculate offsets
    header_size = 6
    dir_entry_size = 16
    data_offset = header_size + (dir_entry_size * len(images))

    # Build ICO file
    ico_data = io.BytesIO()

    # Write header
    ico_data.write(struct.pack('<HHH', 0, 1, len(images)))  # reserved, type (1=icon), count

    # Write directory entries
    current_offset = data_offset
    for i, (img, data) in enumerate(zip(images, image_data)):
        width = img.width if img.width < 256 else 0  # 0 means 256
        height = img.height if img.height < 256 else 0

        ico_data.write(struct.pack('<BBBB', width, height, 0, 0))  # width, height, colors, reserved
        ico_data.write(struct.pack('<HH', 1, 32))  # planes, bpp
        ico_data.write(struct.pack('<I', len(data)))  # size of image data
        ico_data.write(struct.pack('<I', current_offset))  # offset to image data

        current_offset += len(data)

    # Write image data
    for data in image_data:
        ico_data.write(data)

    # Save to file
    with open(output_path, 'wb') as f:
        f.write(ico_data.getvalue())

    return len(images)

def main():
    """Generate multi-resolution ICO file"""
    # Generate icons at standard Windows icon sizes (up to 256 for ICO compatibility)
    # Note: ICO format typically supports up to 256x256 best, larger sizes should be PNG
    ico_sizes = [16, 24, 32, 48, 64, 128, 256]
    ico_images = [create_icon(size) for size in ico_sizes]

    # Save as ICO file with multiple resolutions
    output_path = 'WavPlayer.ico'

    # Save ICO file with multiple resolutions embedded using manual ICO creator
    try:
        num_sizes = create_ico_file(ico_images, output_path)
        print(f"[OK] Generated {output_path} with {num_sizes} sizes: {ico_sizes}")
    except Exception as e:
        print(f"Error: ICO creation failed: {e}")
        import traceback
        traceback.print_exc()
        raise

    # Save preview PNGs at useful sizes
    # 512x512 for high-DPI displays and preview
    icon_512 = create_icon(512)
    icon_512.save('icon_preview.png')
    print(f"[OK] Generated icon_preview.png (512x512) for preview")

    # Save a 500x500 PNG specifically for About dialog
    icon_500 = create_icon(500)
    icon_500.save('icon_500.png')
    print(f"[OK] Generated icon_500.png (500x500) for About dialog")

    # Save a 256x256 PNG for other uses
    ico_images[-1].save('icon_256.png')
    print(f"[OK] Generated icon_256.png (256x256) for general use")

    # Save a 48x48 PNG for smaller displays
    ico_images[3].save('icon_48.png')
    print(f"[OK] Generated icon_48.png (48x48) for small displays")

if __name__ == '__main__':
    main()
