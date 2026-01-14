#!/bin/bash

# Visual Colors
GREEN='\033[0;32m'
RED='\033[0;31m'
CYAN='\033[0;36m'
NC='\033[0m' # No Color

# File Names
SOURCE_IMG="beautiful.bmp"
SECRET_FILE="secret.txt"
STEGO_IMG="stego_output.bmp"
DECODED_FILE="decoded_output.txt"
EXECUTABLE="./stego"

echo -e "${CYAN}=======================================${NC}"
echo -e "${CYAN}   LSB Steganography Automation Test   ${NC}"
echo -e "${CYAN}=======================================${NC}"

# 1. Check if Source Image Exists
if [ ! -f "$SOURCE_IMG" ]; then
    echo -e "${RED}[ERROR] Source image '$SOURCE_IMG' not found!${NC}"
    echo "Please place a valid .bmp file named '$SOURCE_IMG' in this folder."
    exit 1
fi

# 2. Compile the Project
echo -e "🔨 ${CYAN}Compiling project...${NC}"
gcc -o stego main.c encode.c decode.c
if [ $? -ne 0 ]; then
    echo -e "${RED}[FAIL] Compilation failed.${NC}"
    exit 1
fi
echo -e "${GREEN}[PASS] Compilation successful.${NC}"

# 3. Create a Dummy Secret File
echo -e "📝 ${CYAN}Creating dummy secret file...${NC}"
echo "This is a Top Secret Message for testing LSB logic!" > $SECRET_FILE
echo -e "${GREEN}[PASS] Created '$SECRET_FILE'${NC}"

# 4. Run Encoding
echo -e "🔒 ${CYAN}Running Encoding...${NC}"
$EXECUTABLE -e $SOURCE_IMG $SECRET_FILE $STEGO_IMG
if [ $? -ne 0 ]; then
    echo -e "${RED}[FAIL] Encoding process failed.${NC}"
    exit 1
fi

if [ -f "$STEGO_IMG" ]; then
    echo -e "${GREEN}[PASS] Generated '$STEGO_IMG'${NC}"
else
    echo -e "${RED}[FAIL] Stego image was not created.${NC}"
    exit 1
fi

# 5. Run Decoding
echo -e "🔓 ${CYAN}Running Decoding...${NC}"
$EXECUTABLE -d $STEGO_IMG $DECODED_FILE
if [ $? -ne 0 ]; then
    echo -e "${RED}[FAIL] Decoding process failed.${NC}"
    exit 1
fi

if [ -f "$DECODED_FILE" ]; then
    echo -e "${GREEN}[PASS] Generated '$DECODED_FILE'${NC}"
else
    echo -e "${RED}[FAIL] Decoded file was not created.${NC}"
    exit 1
fi

# 6. Verify Content (Diff Check)
echo -e "🔍 ${CYAN}Verifying data integrity...${NC}"
DIFF_OUTPUT=$(diff $SECRET_FILE $DECODED_FILE)

if [ "$DIFF_OUTPUT" == "" ]; then
    echo -e "${GREEN}=======================================${NC}"
    echo -e "${GREEN}   ✅ SUCCESS: Secret matches Decoded!  ${NC}"
    echo -e "${GREEN}=======================================${NC}"
else
    echo -e "${RED}=======================================${NC}"
    echo -e "${RED}   ❌ FAIL: Content Mismatch!           ${NC}"
    echo -e "${RED}=======================================${NC}"
    echo "Diff Output:"
    echo "$DIFF_OUTPUT"
fi

# Optional: Clean up
# rm stego $SECRET_FILE $STEGO_IMG $DECODED_FILE