import os
import sys

def standard_to_cute_bf(standard_code):
    mapping = {
        '>': '好',
        '<': '耶',
        '+': '啊',
        '-': '坏',
        '.': '哦',
        ',': '亲',
        '[': '，',
        ']': '。'
    }
    return ''.join(mapping.get(char, '') for char in standard_code)

if __name__ == '__main__':
    if len(sys.argv) != 2:
        print("Usage: python bf_comp.py <filename>")
        sys.exit(1)

    filename = sys.argv[1]
    with open(filename, 'r') as file:
        standard_code = file.read()
        cute_code = standard_to_cute_bf(standard_code)
        print(cute_code)