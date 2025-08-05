# Now let's test the compilation
import subprocess
import os

print("Testing compilation...")

try:
    # Try to compile
    result = subprocess.run(['make', 'all'], capture_output=True, text=True, cwd='.')
    
    if result.returncode == 0:
        print("✅ Compilation successful!")
        print("Server and client built successfully.")
        
        # List the files created
        files = [f for f in os.listdir('.') if f in ['library_server', 'library_client']]
        if files:
            print(f"Generated executables: {', '.join(files)}")
    else:
        print("❌ Compilation failed:")
        print("STDOUT:", result.stdout)
        print("STDERR:", result.stderr)
        
except FileNotFoundError:
    print("Make command not found. Please compile manually:")
    print("gcc -Wall -Wextra -std=c99 -pthread -o library_server server.c books.c members.c issuerecord.c payment.c reports.c fileutil.c config.c")
    print("gcc -Wall -Wextra -std=c99 -pthread -o library_client client.c")
    
except Exception as e:
    print(f"Error during compilation: {e}")

# Also show the current directory contents
print("\nCurrent directory files:")
for f in sorted(os.listdir('.')):
    if f.endswith(('.c', '.h', '.o')) or f in ['library_server', 'library_client', 'Makefile']:
        print(f"  {f}")