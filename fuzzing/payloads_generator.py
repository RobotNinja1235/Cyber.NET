import random
import string
import os

def random_string(length):
    characters = string.ascii_letters + string.digits + string.punctuation
    user_name = ''.join(random.choice(characters) for i in range(length))
    return user_name

GUEST_USER: str = 'RoeiLevi'
PASSWORD: str = 'RLo1234#^#&@1'
CHOICE: str = '2'

def test_guest_changing_password(junk_data):
    count = 0
    for data1 in junk_data:
        for data2 in junk_data:
            if data1 == data2 and data1 != '':
                data2 = data2[-1] + data2[1:]
            with open(f'payloads/guest_changing_password/file{count}', 'w') as f:
                f.write(f'2\n{GUEST_USER}\n{PASSWORD}\n2\n')
                f.write(data1 + '\n')
                f.write(data2 + '\n')
            count += 1


def test_guest_main_choice(junk_data):
    count = 0
    for data in junk_data:
        with open(f'payloads/guest_main_choice/file{count}', 'w') as f:
            f.write(f'2\n{GUEST_USER}\n{PASSWORD}\n')
            f.write(data + '\n')
        count += 1


def test_main_choice(junk_data):
    count = 0
    user_options = ['1', '2']
    for user_option in user_options:
        for data1 in junk_data:
            for data2 in junk_data:
                with open(f'payloads/main_choice/file{count}', 'w') as f:
                    f.write(user_option + '\n')
                    f.write(data1 + '\n')
                    f.write(data2 + '\n')
                count += 1

junk_data = []

for i in range(100):
    junk_data.append(random_string(i))

os.mkdir('payloads')
os.mkdir('payloads/main_choice')
os.mkdir('payloads/guest_main_choice')
os.mkdir('payloads/guest_changing_password')

test_main_choice(junk_data)
test_guest_main_choice(junk_data)
test_guest_changing_password(junk_data)