#!/usr/bin/env python3

"""

# ====================================================================================================
# Description   : LDAP Enumeration Tool - Stealthy Cybersecurity Lab Version
# Tools         : Python with ldap3
# Developer     : Sorathiya Viral (Sileosec)
# Version       : v2.0
# Date          : 16-Dec-2025
# ====================================================================================================

# Stealth Features Added

    + Random delays between operations (1-5s)
    + Small paged searches (5-20 results/page)  
    + Single connection, read-only strategy
    + Common attributes only (no suspicious requests)
    + Fallback search strategies (version agnostic)
    + Normal client behavior mimicry

# Usage Instructions

    1. python ldap_enum.py
    2. Enter target details when prompted:

        + Target IP/Domain name (e.g., 10.10.1.22 or dc01.domain.com)
        + LDAP Port (389 for LDAP, 636 for LDAPS)
        + Base DN (e.g., dc=domain,dc=com)

            Example Inputs:
            dc=ceh,dc=com           <- Domain root (RECOMMENDED)
            dc=example,dc=local
            dc=lab,dc=corp,dc=net  
            cn=Users,dc=domain,dc=com  <- Users container
            ou=Staff,dc=example,dc=local

# Detection Evasion

    ✅ Anonymous bind only (no credential spraying)
    ✅ Low query volume (2-4 total queries MAX)
    ✅ Standard attributes (sAMAccountName, name, mail)
    ✅ Paged results (no massive dumps)
    ✅ Random timing (human-like delays 1-5s)
    ✅ Legitimate rootDSE queries (ALL clients do this)
    ✅ Conservative limits (size_limit=20-25)

# Expected Results from CEH Lab

    ✅ Anonymous bind: SUCCESS (10.10.4.22 confirmed)
    ✅ Naming Contexts: DC=CEH,DC=com (domain confirmed)
    ✅ User enumeration: Active accounts listed

"""

import ldap3
from ldap3 import Server, Connection, ALL, SUBTREE
import sys
import time
import random

def get_user_input():
    """Get validated target information from user."""
    print (" ")
    print("LDAP Enumeration Tool - Stealth Mode")
    print("=" * 50)
    
    while True:
        target = input("Enter target IP/hostname: ").strip()
        if target:
            break
        print("Target cannot be empty.")
    
    while True:
        try:
            port = int(input("Enter LDAP port (389 or 636): "))
            if port in [389, 636]:
                break
            print("Please use 389 (LDAP) or 636 (LDAPS).")
        except ValueError:
            print("Please enter a valid port number.")
    
    while True:
        base_dn = input("Enter base DN (e.g., dc=domain,dc=com): ").strip()
        if base_dn:
            break
        print("Base DN cannot be empty.")
    
    use_ssl = port == 636
    return target, port, base_dn, use_ssl

def stealth_delay(min_sec=1, max_sec=3):
    """Random delay to mimic human behavior."""
    delay = random.uniform(min_sec, max_sec)
    time.sleep(delay)

def enumerate_ldap(target, port, base_dn, use_ssl):
    """Stealthy LDAP enumeration - VERSION COMPATIBLE."""
    
    server = Server(target, port=port, get_info=ALL, use_ssl=use_ssl)
    conn = Connection(server, auto_bind=False)
    
    try:
        print("Testing anonymous bind...")
        stealth_delay(1, 2)
        
        if conn.bind():
            print("SUCCESS: Anonymous bind established")
        else:
            print("FAILED: Anonymous bind rejected")
            return False
        
        # FIXED: Safe server info - handles all ldap3 versions
        stealth_delay(1, 3)
        print("\nServer Information:")
        print(f"Naming Contexts: {server.info.naming_contexts}")
        
        # Safe supported controls check (version compatible)
        try:
            controls = getattr(server.info, 'supported_control', 
                             getattr(server.info, 'supportedControls', None))
            if controls:
                print(f"Supported Controls: {len(controls)}")
            else:
                print("Supported Controls: Not available")
        except:
            print("Supported Controls: Not available")
        
        # User enumeration
        stealth_delay(2, 4)
        print("\nEnumerating active users...")
        user_filter = '(&(objectClass=user)(!(userAccountControl:1.2.840.113556.1.4.803:=2)))'
        
        user_count = conn.search(
            search_base=base_dn,
            search_filter=user_filter,
            search_scope=SUBTREE,
            attributes=['sAMAccountName', 'name', 'mail'],
            paged_size=10,
            size_limit=20
        )
        
        if user_count > 0:
            print(f"Found {user_count} active user accounts:")
            for entry in conn.entries:
                sam = str(entry.sAMAccountName) if entry.sAMAccountName else 'N/A'
                name = str(entry.name) if entry.name else 'N/A'
                print(f"  - {sam} ({name})")
        else:
            # Try simpler user filter
            print("Trying basic user search...")
            user_count = conn.search(
                search_base=base_dn,
                search_filter='(objectClass=user)',
                search_scope=SUBTREE,
                attributes=['sAMAccountName', 'name'],
                size_limit=20
            )
            if user_count > 0:
                print(f"Found {user_count} users:")
                for entry in conn.entries:
                    sam = str(entry.sAMAccountName) if entry.sAMAccountName else 'N/A'
                    print(f"  - {sam}")
            else:
                print("No users accessible via anonymous bind")
        
        # Directory scan
        stealth_delay(2, 4)
        print("\nDirectory structure scan...")
        obj_count = conn.search(
            search_base=base_dn,
            search_filter='(objectClass=*)',
            search_scope=SUBTREE,
            attributes=['objectClass', 'dn'],
            size_limit=25
        )
        
        print(f"Directory objects accessible: {obj_count}")
        if obj_count > 0:
            print("Scan completed successfully")
        
        print("\nEnumeration completed - stealth mode")
        return True
        
    except Exception as e:
        print(f"ERROR: {e}")
        return False

def main():
    """Main execution."""
    try:
        target, port, base_dn, use_ssl = get_user_input()
        
        print(f"\nTarget: {target}:{port}")
        print(f"Base DN: {base_dn}")
        print(f"Mode: {'LDAPS' if use_ssl else 'LDAP'}")
        print("-" * 50)
        
        success = enumerate_ldap(target, port, base_dn, use_ssl)
        
        if success:
            print("\nScan completed successfully")
        else:
            print("\nScan failed or access restricted")
            
    except KeyboardInterrupt:
        print("\n\nScan aborted by user")
    except Exception as e:
        print(f"Critical error: {e}")
    
    finally:
        print("Connection closed")

if __name__ == "__main__":
    main()