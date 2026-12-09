# LSB Image Steganography

A command-line **LSB (Least Significant Bit) Image Steganography** tool written in C that hides a text file (`.txt`) inside a 24-bit BMP image (`.bmp`) and extracts it back without visibly altering the image.

---

## Features

- **LSB Encoding (`-e`):** Embeds secret text data into the least significant bits of a 24-bit BMP image's pixel bytes.
- **LSB Decoding (`-d`):** Extracts and reconstructs the hidden text file from a stego BMP image.
- **Magic String Verification:** Embeds and validates a predefined `MAGIC_STRING` to confirm whether an image contains hidden data before decoding.
- **Capacity Validation:** Automatically calculates image capacity (`width × height × 3`) to ensure the BMP image is large enough to hold the magic string, metadata, and secret file.
- **Default Output Handling:** Automatically outputs `default.bmp` during encoding or `default_dec.txt` during decoding if no output filename is specified.

---

## How It Works

### Encoding Pipeline
1. Validates command-line arguments (`.bmp` source image, `.txt` secret file, optional `.bmp` output).
2. Checks if the source image has sufficient byte capacity.
3. Copies the 54-byte BMP header directly to the stego image.
4. Encodes the **Magic String**, **Secret File Extension Size** (32 bits), **Secret File Extension** (`.txt`), **Secret File Size** (32 bits), and **Secret File Data** into the LSBs of the image bytes.
5. Copies all remaining source image bytes to preserve visual integrity.

### Decoding Pipeline
1. Validates command-line arguments (`.bmp` stego image, optional `.txt` output).
2. Skips the 54-byte BMP header.
3. Decodes and verifies the **Magic String**.
4. Extracts the **Extension Size**, **Extension**, and **Secret File Size** from the LSBs.
5. Reconstructs the hidden bytes and writes them to the output text file.

---

## Project Structure

```text
.
├── main.c          # Command-line argument parsing and mode selection (-e / -d)
├── encode.h        # EncodeInfo struct and encoding function prototypes
├── encode.c        # BMP header copy, capacity check, and LSB encoding logic
├── decode.h        # DecodeInfo struct and decoding function prototypes
├── decode.c        # Magic string verification and LSB decoding logic
├── types.h         # Custom types (uint, Status, OperationType)
├── common.h        # Shared constants (MAGIC_STRING)
└── secret.txt      # Sample secret text file for testing
