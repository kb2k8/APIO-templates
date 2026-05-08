import os
import json

def generate_snippets(folder_path, output_file="cpp_snippets.json"):
    snippets = {}

    # Check if the directory exists
    if not os.path.exists(folder_path):
        print(f"Error: Folder '{folder_path}' not found.")
        return

    # Iterate through files in the folder
    for filename in os.listdir(folder_path):
        if filename.endswith(".cpp"):
            file_path = os.path.join(folder_path, filename)
            prefix = os.path.splitext(filename)[0] # Filename without .cpp

            try:
                # Use open() instead of os.path.write()
                with open(file_path, 'r', encoding='utf-8') as f:
                    # Read lines and remove the trailing newline character
                    lines = [line.rstrip('\n') for line in f.readlines()]

                # Build the snippet object
                snippets[prefix] = {
                    "prefix": prefix,
                    "body": lines,
                    "description": ""
                }
                print(f"Processed: {filename}")
            except Exception as e:
                print(f"Failed to process {filename}: {e}")

    # Corrected file writing logic
    try:
        with open(output_file, 'w', encoding='utf-8') as out:
            json.dump(snippets, out, indent=4)
        print(f"\nSuccess! Snippets saved to {os.path.abspath(output_file)}")
    except Exception as e:
        print(f"Error saving JSON file: {e}")

# Your path looks correct now, just make sure the folder exists!
generate_snippets('C:/Users/Khoa/Downloads/APIO_templates/')