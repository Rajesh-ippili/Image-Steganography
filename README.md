# Image-Steganography
A C-based project to hide secret messages inside BMP images using LSB encoding and retrieve them using decoding.
# Image Steganography

## Introduction
Image Steganography is a C-based project used to hide secret
information inside BMP image files using the Least Significant
Bit (LSB) technique.

The hidden information can be retrieved using the decoding process.

## Objective
To implement data hiding and extraction techniques using C
programming and file handling concepts.

## Technologies Used
- C Programming
- File Handling
- Pointers
- Structures
- Bitwise Operations
- Command Line Arguments
- LSB Technique

## Features
- Encode secret text into a BMP image.
- Decode hidden information from a stego image.
- Store secret file extension.
- Store secret file size.
- Support custom output image name.
- Validate input files.

## Encoding
The encoding process hides secret data inside the BMP image
by modifying the Least Significant Bits (LSB) of image bytes.

## Decoding
The decoding process extracts the hidden information from
the stego image using the LSB technique.

## How to Compile

gcc main.c encode.c decode.c -o steganography

## How to Run

### Encoding

./steganography -e beautiful.bmp secret.txt stego.bmp

### Decoding

./steganography -d stego.bmp

## Project Outcome
Successfully implemented image steganography using C programming,
including encoding and decoding operations.
