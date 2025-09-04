#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char* argv[]) {
    const char* input_file = "images.raw";
    const char* output_prefix = "extracted_";
    
    // Allow user to specify input file
    if (argc > 1) {
        input_file = argv[1];
    }
    if (argc > 2) {
        output_prefix = argv[2];
    }
    
    printf("Extracting images from: %s\n", input_file);
    printf("Output prefix: %s\n\n", output_prefix);
    
    // Open the raw file
    FILE* input = fopen(input_file, "rb");
    if (!input) {
        printf("Error: Cannot open file %s\n", input_file);
        return 1;
    }
    
    // Read number of images
    int image_count;
    if (fread(&image_count, sizeof(int), 1, input) != 1) {
        printf("Error: Cannot read image count from file\n");
        fclose(input);
        return 1;
    }
    
    printf("Found %d images in the raw file\n\n", image_count);
    
    // Read image info table
    typedef struct {
        char original_name[256];
        long size;
        long offset;
    } ImageEntry;
    
    ImageEntry* entries = malloc(image_count * sizeof(ImageEntry));
    if (!entries) {
        printf("Error: Memory allocation failed\n");
        fclose(input);
        return 1;
    }
    
    // Calculate offset where image data starts
    long data_start_offset = sizeof(int); // image count
    for (int i = 0; i < image_count; i++) {
        data_start_offset += sizeof(int) + sizeof(long); // name length + size
    }
    
    // Read each image's metadata
    for (int i = 0; i < image_count; i++) {
        int name_len;
        fread(&name_len, sizeof(int), 1, input);
        fread(entries[i].original_name, 1, name_len, input);
        entries[i].original_name[name_len] = '\0';
        fread(&entries[i].size, sizeof(long), 1, input);
        
        // Calculate where this image's data starts
        entries[i].offset = data_start_offset;
        for (int j = 0; j < i; j++) {
            entries[i].offset += entries[j].size;
        }
        
        data_start_offset += name_len; // Add to running total for header size
    }
    
    // Now extract each image
    for (int i = 0; i < image_count; i++) {
        // Create output filename: 001.jpg, 002.jpg, etc.
        char output_filename[512];
        snprintf(output_filename, sizeof(output_filename), "%s%03d.jpg", output_prefix, i + 1);
        
        printf("Extracting %s -> %s (%ld bytes)...", entries[i].original_name, output_filename, entries[i].size);
        
        // Seek to the image data
        fseek(input, entries[i].offset, SEEK_SET);
        
        // Open output file
        FILE* output = fopen(output_filename, "wb");
        if (!output) {
            printf(" Error creating file!\n");
            continue;
        }
        
        // Copy image data
        char buffer[8192];
        long remaining = entries[i].size;
        
        while (remaining > 0) {
            size_t to_read = (remaining > sizeof(buffer)) ? sizeof(buffer) : remaining;
            size_t bytes_read = fread(buffer, 1, to_read, input);
            
            if (bytes_read == 0) break;
            
            fwrite(buffer, 1, bytes_read, output);
            remaining -= bytes_read;
        }
        
        fclose(output);
        printf(" ✓\n");
    }
    
    fclose(input);
    free(entries);
    
    printf("\nExtraction complete! Created %d image files.\n", image_count);
    return 0;
}

// Compilation and usage:
// gcc -o jpeg_extractor jpeg_extractor.c
//
// Usage:
// ./jpeg_extractor [input_raw_file] [output_prefix]
// Examples:
//   ./jpeg_extractor                           # Extract from images.raw as extracted_001.jpg, extracted_002.jpg, etc.
//   ./jpeg_extractor images.raw img_           # Extract as img_001.jpg, img_002.jpg, etc.
//   ./jpeg_extractor my_images.raw photo_      # Extract as photo_001.jpg, photo_002.jpg, etc.