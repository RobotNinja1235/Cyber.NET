import subprocess

def decrypt(message):
    converted_message = ''.join(f"\\x{letter:02x}" for letter in message)
    with open('decrypt.txt', 'w') as f:
        f.write(converted_message)

    i = 0
    result = b'\xff\xff'
    while b'\\x' in result or b'\xff\xff' in result:
        result = subprocess.check_output('./decrypt.out', shell=True)
        print(result)
        i += 1
        if i == 10:
            print("Error: Not a Valid input")
            exit(0)
    return result

def encrypt(message):
    with open('encrypt.txt', 'wb') as f:
        f.write(message)
    result = subprocess.check_output('./encrypt.out', shell=True)
    return result

# select@@@username@@@password@@@where@@@username@@@123
def construct_select_query(message):
    parts = message.split(b'@@@')
    query = b'select '
    i = 1
    while i < len(parts):
        if parts[i] == b'where':
            break
        query += parts[i] + b','
        i += 1

    query = query[:-1] + b' from users'
    while i < len(parts):
        if parts[i] == b'where':
            query += b' where '
            i += 1
            continue
        
        query += parts[i] + b'="'+ decrypt(parts[i+1]) + b'" and '
        i += 2

    if b' where ' in query:
        query = query[:-5] + b';'
    elif b' count(*) ' in query:
        query = query + b';'
    else:
        query = query + b'\\G'

    return query

# insert@@@132@@@465@@@49@@@645
def construct_insert_query(message):
    query = b'insert into users (username, password, role, phone_number, email) values ('
    parts = message.split(b'@@@')
    i = 1
    while i < len(parts):
        query += b'"' + decrypt(parts[i]) + b'",'
        i += 1
    query = query[:-1] + b');'
    return query

# delete@@@123
def construct_delete_query(message):
    query = f'delete from users where username="{decrypt(message.split(b"@@@")[1]).decode()}";'.encode()
    return query

# update@@@username@@@AbcDed@@@password@@@afjfP12@@@where@@@AbcDed
def construct_update_query(message):
    query = b'update users set '
    parts = message.split(b'@@@')
    i = 1
    while i < len(parts):
        if parts[i] == b'where':
            break
        query += parts[i] + b'="'+ decrypt(parts[i+1]) + b'", '
        i += 2

    query = query[:-2] # thats for the ,
    query += b' where username="'+ decrypt(parts[-1]) + b'";'
    return query

def parse_client_request(message):
    query = b''
    if message.startswith(b'select'):
        query = construct_select_query(message)
    elif message.startswith(b'insert'):
        query = construct_insert_query(message)
    elif message.startswith(b'update'):
        query = construct_update_query(message)
    elif message.startswith(b'delete'):
        query = construct_delete_query(message)
    
    return query

def run_command(query):
    with open('sql_query', 'wb') as f:
        f.write(query + b'\n')
    
    print(f'query: {query}')
    result = subprocess.check_output('mysql cyber_net < sql_query', shell=True)
    return result

def handle_client_request(message):
    query = parse_client_request(message)
    print(f'Client message: {query}')
    result = b''
    try:
        result = run_command(query)
        if not result:
            result = b'Empty query'
    except subprocess.CalledProcessError as e:
        result = f'Error executing query: {e}'.encode()
    return result
