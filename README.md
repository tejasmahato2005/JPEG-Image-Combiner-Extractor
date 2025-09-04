# JPEG Image Combiner & Extractor

A simple C toolkit for combining multiple JPEG images into a single raw file and extracting them back as individual images.

## Overview

This project provides two complementary tools:
- **jpeg_combiner**: Combines all JPEG files from a folder into a single `images.raw` file
- **jpeg_extractor**: Extracts individual JPEG files from the raw file with sequential naming

## Files

- `jpeg_combiner.c` - Main program to combine JPEG files
- `jpeg_extractor.c` - Program to extract images back from raw file
- `images.raw` - Output file containing combined images (generated)
- `extracted_XXX.jpg` - Individual extracted images (generated)

## Quick Start

### 1. Setup
```bash
# Clone or download the files
# Ensure you have gcc compiler installed

# Compile both programs
gcc -o jpeg_combiner jpeg_combiner.c
gcc -o jpeg_extractor jpeg_extractor.c
```

### 2. Combine Images
```bash
# Create a folder with your JPEG images
mkdir my_images
# Copy your .jpg/.jpeg files into the folder

# Combine all images
./jpeg_combiner my_images

# This creates images.raw containing all your images
```

### 3. Extract Images
```bash
# Extract back to individual files
./jpeg_extractor

# This creates: extracted_001.jpg, extracted_002.jpg, extracted_003.jpg, etc.
```

## Usage

### JPEG Combiner
```bash
./jpeg_combiner [folder_path] [output_file]
```

**Examples:**
```bash
./jpeg_combiner                    # Process current directory → images.raw
./jpeg_combiner photos             # Process 'photos' folder → images.raw  
./jpeg_combiner pics my_album.raw  # Process 'pics' folder → my_album.raw
```

### JPEG Extractor
```bash
./jpeg_extractor [input_file] [output_prefix]
```

**Examples:**
```bash
./jpeg_extractor                        # Extract images.raw → extracted_001.jpg, extracted_002.jpg...
./jpeg_extractor my_album.raw photo_    # Extract my_album.raw → photo_001.jpg, photo_002.jpg...
```

## How It Works

### File Structure of images.raw
```
[4 bytes] Number of images (int)
[Header] Image metadata table:
  - [4 bytes] Filename length (int)
  - [N bytes] Original filename (string)  
  - [8 bytes] File size (long)
[Data] Raw JPEG file contents concatenated
```

### Features
- ✅ Processes both `.jpg` and `.jpeg` extensions
- ✅ Preserves original image quality (no compression)
- ✅ Cross-platform compatible (Windows/Mac/Linux)
- ✅ Memory efficient buffered file operations
- ✅ Progress feedback during processing
- ✅ Error handling for file operations
- ✅ Sequential numbering for extracted files

## Supported Formats

**Input:** JPEG files (.jpg, .jpeg)
**Output:** Raw binary file + extracted JPEG files

## Examples

### Typical Workflow
```bash
# 1. Organize your images
mkdir vacation_photos
cp *.jpg vacation_photos/

# 2. Combine them
./jpeg_combiner vacation_photos
# Output: images.raw created

# 3. Extract when needed
./jpeg_extractor images.raw vacation_
# Output: vacation_001.jpg, vacation_002.jpg, etc.
```

## Troubleshooting

**"Cannot open directory"**
- Check folder path is correct
- Ensure folder exists and has read permissions

**"No JPEG files found"**
- Verify files have .jpg or .jpeg extensions
- Check files are actually in the specified folder

**"Error loading image" in VS Code**
- This is normal - VS Code preview issue only
- Images are fine! Open with your system's image viewer

**Extracted files won't open**
- Check if original raw file was created successfully
- Ensure no interruption during extraction process

## Requirements

- C compiler (gcc recommended)
- Standard C libraries
- File system access permissions

## License

Free to use and modify for any purpose.

## Contributing

Feel free to submit improvements, bug fixes, or feature requests!
