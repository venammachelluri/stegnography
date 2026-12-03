# stegnography
Implemented a Steganography project in C to hide secret text messages inside BMP image files using the Least Significant Bit (LSB) technique. The project supports encoding and decoding messages while preserving the visual appearance of the original image.

## Sample Execution

### 1. Encoding Process

**Command:**
```bash
./a.out -e beautiful.bmp secret_file.txt
```

**Output:**

```text
Validating encode arguments...
Output image file not provided. Using default: default_stego.bmp
Done. All arguments validated successfully.

Opening required files...
Source image file opened successfully: beautiful.bmp
Secret file opened successfully: secret_file.txt
Output image file opened successfully: default_stego.bmp
Done. All files opened successfully.

Checking image capacity...
Source image file: beautiful.bmp
width = 1024
height = 768
Image capacity: 2359296 bytes
Secret file: secret_file.txt
Done. Secret file is not empty
Secret file size = 9 bytes
Total bytes to encode = 184 bytes
Checking if image has enough capacity...
Done. Image has sufficient capacity

All validation checks passed successfully.

<----- Starting encoding process ----->

Copying image header from source image to output image...
Done. BMP header copied successfully.
Encoding magic string...
Done. Magic string encoded successfully.
Encoding secret file extension...
Done. Secret file extension encoded successfully.
Encoding secret file data...
Done. Secret file data encoded successfully.
Copying remaining image data...
Done. Remaining image data copied successfully.

<----- Encoding completed successfully. Stego image created: default_stego.bmp ----->
```

**Result:** Secret message successfully encoded into `default_stego.bmp` using the LSB technique.



### 2. Decoding Process

**Command:**
```bash
./a.out -d stego.bmp output.txt
```

**Output:**

```text
Validating decode arguments...
Done. All arguments validated successfully.

Opening stego image...
Stego image opened successfully: stego.bmp
Done. Stego image opened successfully.

<----- Starting decoding process ----->

Decoding magic string...
Done. Magic string decoded successfully.
Decoded magic string = #*
Magic string verified successfully.
Decoding secret file extension...
Decoded extension size = 4
Decoded extension = .txt
Output file name = output.txt.txt
Done. Secret file extension decoded successfully.
Decoding secret file size...
Decoded secret file size = 9 bytes
Done. Secret file size decoded successfully.
Decoding secret file data...
Done. Secret file data decoded successfully.

<----- Decoding completed successfully. Secret file created: output.txt.txt ----->
```

**Result:** Secret message successfully decoded from `stego.bmp`.

### Project Output

- `default_stego.bmp` – Encoded image generated during encoding.
- `stego.bmp` – Image used for decoding.
- `output.txt.txt` – Successfully decoded secret file.
