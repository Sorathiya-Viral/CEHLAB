# import ldap3
# target = '10.10.1.22'
# server = ldap3.Server(target, get_info=ldap3.ALL , port=389)
# connection = ldap3.Connection(server)
# print(f"\nConnection Bind Status :\n {connection.bind()}")
# print(f"\nServer Information {target} :\n\n {server.info}")
# print("\n")
# connection.search(search_base='DC=CEH,DC=com', search_filter='(&(objectClass=*))', search_scope='SUBTREE', attributes='*')
# print(connection.entries)

from ldap3 import Server, Connection, ALL, SUBTREE

# Step 1: Define target server and base DN
target_ip = '10.10.1.22'  # Replace with your target
base_dn = 'dc=ceh,dc=com'  # Replace with your domain

# Step 2: Create server object
server = Server(target_ip, get_info=ALL, port=389)

# Step 3: Create connection (anonymous bind)
conn = Connection(server)
if not conn.bind():
    print("Bind failed. Try with credentials.")
else:
    print("Bind successful!")

    # Step 4: Get naming context and server info
    print("Naming contexts:", server.info.naming_contexts)
    print("Server info:", server.info)

    # Step 5: Search for all users
    conn.search(
        search_base=base_dn,
        search_filter='(objectClass=person)',
        search_scope=SUBTREE,
        attributes=['cn', 'mail', 'userPassword']
    )

    # Step 6: Print results
    for entry in conn.entries:
        print(entry)

    # Step 7: (Optional) Dump all objects
    conn.search(
        search_base=base_dn,
        search_filter='(objectClass=*)',
        search_scope=SUBTREE,
        attributes='*'
    )
    print("All directory objects:")
    for entry in conn.entries:
        print(entry)

conn.unbind()
