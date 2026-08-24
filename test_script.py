import subprocess
import sys
import random
import time

# Helper function to dynamically calculate expected overlapping matches
def count_expected_matches(dictionary, text):
    expected_matches = 0
    for word in dictionary:
        pos = text.find(word)
        while pos != -1:
            expected_matches += 1
            pos = text.find(word, pos + 1) # Advance by 1 for overlapping matches
    return expected_matches

# Define complex, long test cases (>8 patterns, >100 char text)
TEST_CASES = [
    {
        "name": "Server Log Parsing (Keywords)",
        "dictionary": ["error", "warn", "info", "debug", "fatal", "exception", "failed", "timeout", "null", "crash"],
        "text": "info: system started. warn: cpu high. error: timeout waiting for db. exception: null pointer. fatal error: crash. failed to restart. debug: retrying. fatal error: timeout again."
    },
    {
        "name": "DNA Sequence Overlaps",
        "dictionary": ["at", "gc", "atg", "cgc", "gcat", "atgc", "cgcat", "gcatg", "atgcat", "tgc"],
        "text": "atgcatgcatgcatgcatgcatgcatgcatgcatgcatgcatgcatgcatgcatgcatgcatgcatgcatgcatgcatgcatgcatgcatgcatgcatgcat"
    },
    {
        "name": "Binary/Repetitive Overlap Edge Case",
        "dictionary": ["a", "aa", "aaa", "aaaa", "b", "bb", "ab", "ba", "aba", "bab"],
        "text": "aaaaababaaaababaaaababaaaababaaaababaaaababaaaababaaaababaaaababaaaababaaaababaaaababaaaababaaaababa"
    }
]

def compile_cpp():
    print("Compiling main.cpp with -O3 optimization...")
    result = subprocess.run(["g++", "-O3", "main.cpp", "-o", "aho_corasick"], capture_output=True, text=True)
    if result.returncode != 0:
        print("Compilation failed:\n", result.stderr)
        sys.exit(1)
    print("Compilation finished successfully.\n")

def run_small_tests():
    passed = 0
    for i, tc in enumerate(TEST_CASES):
        # Dynamically calculate the expected matches for accuracy
        expected_count = count_expected_matches(tc['dictionary'], tc['text'])
        
        input_data = f"{len(tc['dictionary'])}\n" + "\n".join(tc['dictionary']) + f"\n{tc['text']}\n"
        process = subprocess.run(["./aho_corasick"], input=input_data, capture_output=True, text=True)
        
        # Count the number of non-empty lines printed by the C++ code
        actual_matches = len([line for line in process.stdout.split('\n') if line.strip()])
        
        if actual_matches == expected_count:
            print(f"Test {i+1} - {tc['name']}: passed with {actual_matches} overlapping matches")
            passed += 1
        else:
            print(f"Test {i+1} - {tc['name']}: expected {expected_count} matches, but found {actual_matches}")
            
    print(f"\nSmall tests complete: {passed} of {len(TEST_CASES)} passed.\n")

def run_massive_stress_test():
    print("-" * 50)
    print("Starting the large stress test...")
    print("-" * 50)
    
    alphabet = ['a', 'c', 'g', 't']
    
    # Generate 2,000 random patterns
    dictionary = []
    for _ in range(2000):
        length = random.randint(5, 20)
        dictionary.append("".join(random.choices(alphabet, k=length)))
        
    # Generate 500,000 character target text
    text = "".join(random.choices(alphabet, k=500000))
    
    print("Generated a dictionary with 2,000 patterns.")
    print("Generated target text with 500,000 characters.")
    
    # 1. NAIVE PYTHON SEARCH
    print("\nRunning the Python search to calculate the expected matches...")
    start_naive = time.time()
    expected_matches = count_expected_matches(dictionary, text)
    end_naive = time.time()
    print(f"Python search time: {end_naive - start_naive:.4f} seconds")
    print(f"Expected matches: {expected_matches}")
    
    # 2. C++ AHO-CORASICK SEARCH
    input_data = f"{len(dictionary)}\n" + "\n".join(dictionary) + f"\n{text}\n"
    
    print("\nRunning the C++ Aho-Corasick search...")
    start_ac = time.time()
    process = subprocess.run(["./aho_corasick"], input=input_data, capture_output=True, text=True)
    end_ac = time.time()
    
    actual_matches = len([line for line in process.stdout.split('\n') if line.strip()])
    
    print(f"Aho-Corasick search time: {end_ac - start_ac:.4f} seconds (including output overhead)")
    print(f"Matches found: {actual_matches}")
    
    # 3. VERDICT
    print("\n--- Results ---")
    if actual_matches == expected_matches:
        print("The C++ output matches the Python result.")
        speedup = (end_naive - start_naive) / (end_ac - start_ac + 0.0001)
        print(f"Aho-Corasick was about {speedup:.1f}x faster than the Python search.")
    else:
        print("The match counts do not agree.")

if __name__ == "__main__":
    compile_cpp()
    run_small_tests()
    run_massive_stress_test()