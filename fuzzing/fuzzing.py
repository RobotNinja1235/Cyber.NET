import subprocess
import os
import argparse


PROGRAM_PATH:str = "../program/a.out"
PAYLOADS_PATH: str = "payloads"
RESULT_FILE_PATH: str = "results.txt"

ERROR_NUM: int = 1
PAYLOAD_NUM: int = 1

def save_result_to_file(input_file_path, return_code):
    global ERROR_NUM
    with open(RESULT_FILE_PATH, 'a') as result_file:
        result_file.write('--------------------------------------------\n')
        result_file.write(f'Error num {ERROR_NUM}\n')
        result_file.write(f'The payload path {input_file_path} returned an error\n')
        result_file.write(f'The received signal number was {-1 * return_code}\n')
        result_file.write('--------------------------------------------\n')

def run_c_binary_with_input(input_file_path):
    global ERROR_NUM
    try:
        with open(input_file_path, 'r') as input_file:
            result = subprocess.run([PROGRAM_PATH], stdin=input_file, stdout=subprocess.DEVNULL, text=True, check=True)
            print(f"Exit code: {result.returncode}")
    except subprocess.CalledProcessError as e:
        print(f'Error number {ERROR_NUM} detected')
        save_result_to_file(input_file_path, e.returncode)
        ERROR_NUM += 1

def run_payload_folder(folder_name):
    global PAYLOAD_NUM
    payloads_names = os.listdir(folder_name)
    for payload_name in payloads_names:
        print(f'Running payload number {PAYLOAD_NUM}')
        run_c_binary_with_input(os.path.join(folder_name, payload_name))
        PAYLOAD_NUM += 1

def run_main_choice():
    print('######Running Main Choice######')
    run_payload_folder('payloads/main_choice')

def run_guest_main_choice():
    print('######Running Guest Main Choice######')
    run_payload_folder('payloads/guest_main_choice')

def run_guest_change_password():
    print('######Running Guest Change Password######')
    run_payload_folder('payloads/guest_changing_password')

def run_all_payloads():
    print('######Running All Payloads######')
    run_main_choice()
    run_guest_main_choice()
    run_guest_change_password()


parser = argparse.ArgumentParser(description='Fuzzing attack commander')

# Create sub-parsers
subparsers = parser.add_subparsers(dest='payload_type', help='Which payload type do you want to run')

# Create a sub-parser for the 'add' operation
add_parser = subparsers.add_parser('main_choice', help='Run main choice payloads')
add_parser = subparsers.add_parser('guest_main_choice', help='Run guest main choice payloads')
add_parser = subparsers.add_parser('guest_change_password', help='Run guest change password payloads')
add_parser = subparsers.add_parser('all', help='Run all the payloads')

# Parse the command-line arguments
args = parser.parse_args()

if args.payload_type == 'main_choice':
    run_main_choice()
elif args.payload_type == 'guest_main_choice':
    run_guest_main_choice()
elif args.payload_type == 'guest_change_password':
    run_guest_change_password()
elif args.payload_type == 'all':
    run_all_payloads()
