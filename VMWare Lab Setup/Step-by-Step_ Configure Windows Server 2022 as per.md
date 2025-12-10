<img src="https://r2cdn.perplexity.ai/pplx-full-logo-primary-dark%402x.png" class="logo" width="120"/>

## Step-by-Step: Configure Windows Server 2022 as per Your Lab Manual

Follow these steps to install and configure Windows Server 2022 Standard Evaluation (Desktop Experience) for your lab, matching your manual’s requirements.

---

**1. Create the Virtual Machine**

- Open your virtualization software (VMware, VirtualBox, Hyper-V).
- Create a new VM:
    - Name: **Server2022**
    - OS: **Windows Server 2022**
    - CPU: At least 2 vCPUs
    - RAM: At least 4 GB (8 GB recommended)
    - Disk: **80–100 GB** (monolithic, as per your manual)
    - Network: Connect to the lab network (Bridged or Internal, as required)
- Mount the Windows Server 2022 ISO as the installation media[^1_8].

---

**2. Install Windows Server 2022 (Desktop Experience)**

- Start the VM and boot from the ISO.
- Select language, time, and keyboard layout; click **Next**.
- Click **Install Now**.
- Choose **Windows Server 2022 Standard Evaluation (Desktop Experience)** and click **Next**[^1_3][^1_5][^1_8].
- Accept the license terms.
- Select **Custom: Install Windows Server Operating System only**[^1_3][^1_5][^1_8].
- Select the disk (80–100 GB) and click **Next** to install.
- Wait for installation to complete and the VM to restart[^1_3][^1_5][^1_8].

---

**3. Initial Setup**

- On first boot, set the **Administrator** password.
- Press **Ctrl+Alt+Del**, log in as Administrator with the password you set[^1_5][^1_8].

---

**4. Set Computer Name and Network Configuration**

- Open **Server Manager** (launches automatically or via Start menu).
- Click **Local Server**.
- Click the computer name to rename it to **Server2022**. Restart when prompted[^1_6].
- Configure the network:
    - Go to **Network \& Internet > Ethernet > Change adapter options**[^1_5].
    - Right-click your network adapter > **Properties**.
    - Select **Internet Protocol Version 4 (TCP/IPv4)** > **Properties**.
    - Set:
        - **IP Address**: 10.10.1.22
        - **Subnet Mask**: 255.255.255.0
        - **Default Gateway**: 10.10.1.1
        - **Preferred DNS**: 1.1.1.1
    - Click OK to apply[^1_5][^1_6].
- Optionally, set the time zone and enable Remote Desktop (in **Server Manager > Local Server**).

---

**5. Join or Create Domain (ADDS/DNS)**

- In **Server Manager**, click **Add roles and features**[^1_9].
- Choose **Role-based or feature-based installation**.
- Select your server (**Server2022**).
- Select roles:
    - **Active Directory Domain Services (ADDS)**
    - **DNS Server**
    - **Web Server (IIS)**
- Click **Next** and install required features[^1_9].
- After installation, click the yellow exclamation mark in Server Manager to **Promote this server to a domain controller**.
    - Select **Add a new forest**.
    - Enter **CEH** as the root domain name.
    - Set Directory Services Restore Mode password.
    - Complete the wizard and restart when prompted[^1_9].

---

**6. Install Required Tools**

- **SQL Server 2022**: Download and install as per Microsoft’s instructions.
- **WAMP Server (with DVWA + CEH)**: Download WAMP, install, and set up DVWA as required.
- **IIS**: Already installed if selected during roles setup; otherwise, add via **Add roles and features**[^1_9].
- Configure IIS as needed for your lab.

---

**7. Create and Configure Users**

- Open **Active Directory Users and Computers** from Server Manager.
- Create required users, including **CEH\Administrator** if not already set.

---

**8. Final Checks**

- Verify all IP/network settings.
- Confirm roles (ADDS, DNS, IIS) are working.
- Test domain join from another VM if needed.
- Take a VM snapshot for backup.

---

### Summary Table

| Step | Action |
| :-- | :-- |
| VM Creation | Name, resources, 80–100 GB disk, mount ISO |
| OS Installation | Standard Eval (Desktop Experience), accept license, install to disk |
| Initial Setup | Set admin password, login |
| Rename \& Network | Rename to Server2022, set static IP, gateway, DNS |
| Roles \& Domain | Install ADDS, DNS, IIS; promote to domain controller (domain: CEH) |
| Install Tools | SQL Server 2022, WAMP (DVWA + CEH), verify IIS |
| User Accounts | Ensure CEH\Administrator exists, create other users as needed |
| Finalize | Check configs, test services, snapshot VM |


---

**References:**

- [Step-by-step install/config: 3][^1_3], [^1_5][^1_5], [^1_8][^1_8]
- [Post-install config: 6][^1_6], [^1_9][^1_9]

---

This setup matches your lab manual and will provide a robust environment for your CEH and server-based labs.

<div style="text-align: center">⁂</div>

[^1_1]: https://www.server-world.info/en/note?os=Windows_Server_2022

[^1_2]: https://www.youtube.com/watch?v=PwAsvSyv5mo

[^1_3]: https://softwarekeep.com/blogs/product-guides/windows-server-2022-installation-guide-step-by-step

[^1_4]: https://learn.microsoft.com/en-us/windows-server/get-started/get-started-with-windows-server

[^1_5]: https://www.minitool.com/backup-tips/install-windows-server-2022.html

[^1_6]: https://www.youtube.com/watch?v=fYlVQxnTyvs

[^1_7]: https://www.scribd.com/document/719336584/lab-1-solutions

[^1_8]: https://www.aomeitech.com/cyber-data-backup/install-windows-server-2022-ac.html

[^1_9]: https://www.transip.eu/knowledgebase/configuring-an-active-directory-in-windows-server-2019-or-2022

[^1_10]: https://www.youtube.com/watch?v=fLJifLf_fRE

[^1_11]: https://www.nhr.com.sa/how-to-install-windows-server-2022-a-step-by-step-guide/

[^1_12]: https://www.microsoft.com/en-us/evalcenter/evaluate-windows-server-2022

[^1_13]: https://www.microsoft.com/en-gb/evalcenter/evaluate-windows-server-2016


---

## Features to Install in Step 5 (as per Your Manual/Requirements)

Based on your manual and requirements, you should install the following **roles and features** during the "Add Roles and Features" step in Windows Server 2022:

---

**Core Roles (as per your lab manual):**

- **Active Directory Domain Services (AD DS)**
    - Required for domain creation and management (your domain: CEH).
- **DNS Server**
    - Required for name resolution within your lab domain and network.
- **Web Server (IIS)**
    - Needed for hosting web applications and WAMP/DVWA/CEH tools.
- **File and Storage Services**
    - Installed by default, but ensure it's enabled for file sharing and management.

---

**Additional Features (recommended for your use case):**

- **.NET Framework 3.5 Features** and **.NET Framework 4.8 Features**
    - Required by many server applications, including WAMP and some SQL components.
- **Windows PowerShell**
    - Installed by default, but ensure Windows PowerShell ISE is also added for scripting and automation.
- **Windows Server Backup**
    - Useful for taking system and data backups in a lab environment.
- **Failover Clustering** (optional)
    - Only if you plan to experiment with clustering or high availability.
- **Group Policy Management**
    - Essential for managing domain policies.

---

**For SQL Server 2022 and WAMP:**

- These are **installed separately** after the OS and core roles are set up. However, ensure the following features are enabled to support them:
    - **IIS Management Console** (for web management)
    - **CGI** and **ISAPI Extensions** (under IIS > Application Development)
    - **SMTP Server** (optional, if your labs require email functionality)

---

### **Summary Table**

| Feature/Role | Required for | Install? |
| :-- | :-- | :-- |
| Active Directory Domain Services (AD DS) | Domain setup, authentication | Yes |
| DNS Server | Name resolution in lab network | Yes |
| Web Server (IIS) | Hosting web apps, WAMP, DVWA | Yes |
| File and Storage Services | File sharing, storage management | Yes |
| .NET Framework 3.5/4.8 | App compatibility (WAMP/SQL) | Yes |
| Windows PowerShell ISE | Scripting, automation | Yes |
| Windows Server Backup | Backup/restore lab VM | Yes |
| Group Policy Management | Domain policy management | Yes |
| IIS Management Console | Web server management | Yes |
| CGI, ISAPI Extensions (IIS) | Web app compatibility | Yes |
| Failover Clustering | High availability labs (optional) | Optional |
| SMTP Server | Email functionality (optional) | Optional |


---

**Install these roles and features during the "Add Roles and Features" wizard.**
You can always add more features later if your lab scenario expands[^2_3][^2_6][^2_7].

<div style="text-align: center">⁂</div>

[^2_1]: https://en.wikipedia.org/wiki/Windows_Server_2022

[^2_2]: https://learn.microsoft.com/en-us/windows-server/get-started/hardware-requirements

[^2_3]: https://www.udemy.com/course/windows-server-2022-full-administration-course-100-labs/

[^2_4]: https://projectrunspace.org/how-to-install-windows-server-2022/

[^2_5]: https://www.qa.com/course-catalogue/courses/whats-new-in-windows-server-2022-qaws22wn/

[^2_6]: https://learn.microsoft.com/en-us/windows-server/get-started/whats-new-in-windows-server-2022

[^2_7]: https://www.techtarget.com/searchwindowsserver/tip/Building-a-Hyper-V-home-lab-for-your-certification-needs

[^2_8]: https://www.infosectrain.com/blog/whats-new-in-ceh-v13-ai/


---

## In-Depth Steps: Configure Windows Server 2022 Standard as per Your Lab Manual (Step 5 Onward)


---

### **Step 5: Add Roles and Features**

**A. Open Server Manager**

- Log in as **CEH\Administrator** (password: Pa\$\$w0rd).
- Open **Server Manager** (Start > Server Manager).

**B. Launch Add Roles and Features Wizard**

- Click **Manage** (top right) > **Add Roles and Features**.
- Click **Next** on the "Before you begin" screen.

**C. Installation Type**

- Choose **Role-based or feature-based installation**.
- Click **Next**.

**D. Server Selection**

- Select **Server2022** from the server pool.
- Click **Next**.

**E. Server Roles**
Check the following roles (add features when prompted):

- **Active Directory Domain Services (AD DS)**
- **DNS Server**
- **Web Server (IIS)**
- **FTP Server** (under Web Server > Role Services)
- **File and Storage Services** (should be enabled by default)
- **Select additional management tools if prompted**

Click **Next**.

**F. Features**

- **.NET Framework 3.5 Features** and **.NET Framework 4.8 Features**
- **Windows PowerShell ISE**
- **Group Policy Management**
- **Windows Server Backup** (optional but recommended)
- **Failover Clustering** (optional, for advanced labs)
- **IIS Management Console**
- **CGI** and **ISAPI Extensions** (under IIS Application Development)
- **SMTP Server** (optional, if lab requires email)

Click **Next** after selecting features.

**G. Confirmation and Installation**

- Review your selections.
- Optionally, check **Restart the destination server automatically if required**.
- Click **Install**.
- Wait for installation to complete.

---

### **Step 6: Promote Server to Domain Controller \& DNS**

**A. Promote to Domain Controller**

- After roles install, click the yellow exclamation mark in Server Manager.
- Click **Promote this server to a domain controller**.

**B. Deployment Configuration**

- Select **Add a new forest**.
- Root domain name: **CEH.com**

**C. Domain Controller Options**

- Forest and domain functional level: **Windows Server 2022**
- Check **Domain Name System (DNS) server**.
- Set DSRM (Directory Services Restore Mode) password.

**D. DNS Options**

- Ignore DNS delegation warning (if shown).
- Click **Next**.

**E. Additional Options**

- NetBIOS domain name: **CEH**

**F. Paths**

- Leave default paths for database, log files, and SYSVOL.

**G. Review Options and Install**

- Review configuration.
- Click **Install**.
- Server will reboot after promotion.

---

### **Step 7: Configure Network Settings**

- Open **Control Panel > Network and Sharing Center > Change adapter settings**.
- Right-click your network adapter > **Properties**.
- Select **Internet Protocol Version 4 (TCP/IPv4)** > **Properties**.
- Set:
    - **IP address:** 10.10.1.22
    - **Subnet mask:** 255.255.255.0
    - **Default gateway:** 10.10.1.2
    - **Preferred DNS server:** 8.8.8.8
- Click **OK** and close all dialogs.

---

### **Step 8: Add Active Directory Users**

- Open **Server Manager > Tools > Active Directory Users and Computers**.
- Navigate to **CEH.com > Users**.
- For each user, right-click **Users** > **New > User** and enter:

| Name | Username | Password | Group | Notes |
| :-- | :-- | :-- | :-- | :-- |
| Jason M. | JasonM | qwerty | Administrators |  |
| Martin J. | MartinJ | apple | Users |  |
| Shiela D. | ShielaD | test | Users |  |
| Mark | Mark | cupcake | Users | Windows 10 ENT |
| SQL_srv | SQL_srv | batman | Administrators | Server2019 |
| Joshua | Joshua | cupcake | Users |  |
| DC-Admin | DC-Admin | advance! | Administrators |  |

- After creating, right-click each user > **Properties > Member Of** to add to **Administrators** or **Users** as required.

---

### **Step 9: Configure IIS and FTP**

**A. IIS**

- Open **Server Manager > Tools > Internet Information Services (IIS) Manager**.
- Confirm **Default Web Site** is running.
- Add new sites as needed for your lab.

**B. FTP**

- In IIS Manager, right-click **Sites** > **Add FTP Site**.
- Set FTP root directory and site name.
- Configure bindings and authentication as needed.

---

### **Step 10: Install SQL Server 2022**

- Download SQL Server 2022 installer.
- Run setup, choose **New SQL Server stand-alone installation**.
- Accept defaults or configure as needed for lab.
- Set authentication mode and add **CEH\Administrator** as SQL admin.

---

### **Step 11: Install WAMP Server and WordPress/DVWA**

- Download and install **WampServer**.
- Place **DVWA** and **WordPress** folders in `C:\wamp64\www`.
- Start WAMP services.
- Access **http://localhost:8080/DVWA/login.php**.
- Set DVWA credentials: **admin/password**.

---

### **Step 12: Security \& Policy Settings**

**A. Disable Windows Defender Firewall**

- Open **Control Panel > Windows Defender Firewall**.
- Click **Turn Windows Defender Firewall on or off**.
- Select **Turn off** for both private and public networks.

**B. Disable Password Complexity**

- Open **Server Manager > Tools > Group Policy Management**.
- Right-click **Default Domain Policy** > **Edit**.
- Navigate to **Computer Configuration > Policies > Windows Settings > Security Settings > Account Policies > Password Policy**.
- Set **Password must meet complexity requirements** to **Disabled**.
- Optionally, set **Minimum password length** to **0**.

---

### **Step 13: Final Checks**

- Verify all roles/services are running.
- Test user logins and group memberships.
- Confirm web, FTP, SQL, and DNS functionality.
- Take a VM snapshot for backup.

---

**You have now fully configured your Windows Server 2022 Standard Edition as per your lab manual and requirements.**

<div style="text-align: center">⁂</div>

[^3_1]: https://learn.microsoft.com/en-us/windows-server/identity/ad-ds/deploy/install-active-directory-domain-services--level-100-

[^3_2]: https://www.youtube.com/watch?v=LwYMyF0xbwM

[^3_3]: https://www.techtarget.com/searchwindowsserver/answer/How-to-deploy-a-Windows-Server-2016-domain-controller

[^3_4]: https://www.reddit.com/r/homelab/comments/tan2n4/how_to_setup_a_windows_server_2022_domain/

[^3_5]: https://cloudinfrastructureservices.co.uk/setup-a-domain-controller-on-windows-server/

[^3_6]: https://www.firewall.cx/operating-systems/microsoft/windows-servers/deploying-ad-and-dns-windows-server-2022-elevating-to-domain-controller-role.html

[^3_7]: https://infrasos.com/how-to-setup-active-directory-on-windows-server-2022/

[^3_8]: https://jotelulu.com/en-gb/support/tutorials/how-to-configure-ad-ds-on-your-windows-server/

[^3_9]: https://www.easeus.com/todo-backup-guide/how-to-install-active-directory-on-windows-server-2022.html

[^3_10]: https://learn.microsoft.com/en-us/windows-server/networking/dns/quickstart-install-configure-dns-server


---

# Configure this server as the first Active Directory domain controller in a new forest.

The new domain name is "CEH.com". This is also the name of the new forest.

The NetBIOS name of the domain: CEH

Forest Functional Level: Windows Server 2016

Domain Functional Level: Windows Server 2016

Additional Options:

Global catalog: Yes

DNS Server: Yes

Create DNS Delegation: No

Database folder: C:\Windows\NTDS

Log file folder: C:\Windows\NTDS

SYSVOL folder: C:\Windows\SYSVOL

The DNS Server service will be configured on this computer.

This computer will be configured to use this DNS server as its preferred DNS server.

The password of the new domain Administrator will be the same as the password of the local Administrator of this computer.

These Configuration showing before start configuration and Settings :

Review and suggest as per my manual and req

Your configuration summary for promoting Windows Server 2022 to the first domain controller in a new forest is **correct and appropriate for your lab requirements**. Here’s a review and suggestions based on best practices and your manual:

---

## Review of Your Configuration

| Setting | Value/Choice | Comment |
| :-- | :-- | :-- |
| Domain Name | CEH.com | Matches your manual; using ".com" is fine for labs, but avoid for production if not owned[^4_7]. |
| NetBIOS Name | CEH | Correct, aligns with domain name. |
| Forest Functional Level | Windows Server 2016 | Good; allows for future DCs running 2016/2019/2022. |
| Domain Functional Level | Windows Server 2016 | Good; matches forest level, ensures compatibility. |
| Global Catalog | Yes | Required for first DC. |
| DNS Server | Yes | Required; first DC should host DNS[^4_1][^4_7]. |
| Create DNS Delegation | No | Correct; only needed if integrating with existing DNS infrastructure. |
| Database Folder | C:\Windows\NTDS | Default and recommended. |
| Log File Folder | C:\Windows\NTDS | Default and recommended. |
| SYSVOL Folder | C:\Windows\SYSVOL | Default and recommended. |
| Preferred DNS | This computer | Correct; ensures DC uses itself for DNS. |
| Domain Admin Password | Same as local admin | Standard for first DC promotion; ensure it’s strong and recorded. |


---

## Suggestions \& Best Practices

- **Functional Levels:**
Setting both forest and domain functional levels to Windows Server 2016 is a good choice for lab and compatibility. If you don’t have any older DCs, you could select Windows Server 2019 or 2022, but 2016 is a safe and compatible default[^4_1][^4_3][^4_7].
- **DNS Configuration:**
Letting the DC install and manage DNS is standard for a new forest. The server will set itself as its own preferred DNS, which is correct for AD environments[^4_1][^4_7].
- **Global Catalog:**
The first DC must be a Global Catalog server. You have this set correctly[^4_1].
- **Folders:**
Using the default NTDS and SYSVOL locations is standard and recommended unless you have a specific reason to separate them (e.g., for performance or storage management). For labs, defaults are best[^4_1][^4_7].
- **Administrator Password:**
The domain Administrator account will inherit the local Administrator password, as expected. Make sure this password is secure and documented for lab access[^4_7].
- **DNS Delegation:**
You do not need to create a DNS delegation since this is the first DC and DNS server in your environment[^4_1].

---

## Additional Notes

- **After Promotion:**
    - The server will reboot.
    - You should log in as **CEH\Administrator** using the password you set.
    - Immediately verify DNS and AD DS health using tools like `dcdiag` and `nslookup` within Server Manager[^4_1][^4_7].
- **Lab Domain Name:**
    - Using **CEH.com** is fine for a closed lab. In production, it’s best to use a subdomain you control (e.g., **ad.ceh.com**) to avoid potential conflicts[^4_7].

---

## Conclusion

**Your configuration matches best practices for a first domain controller in a new forest and aligns with your manual and lab requirements.**
No changes are needed. Proceed with the promotion wizard and complete the setup[^4_1][^4_7][^4_8].

---

> “If this is a new domain you should select the highest available [functional level] option. You should only choose older options if you have older domain controllers in your domain or forest.”[^4_1]

---

If you have specific needs for advanced features or integration with other environments, adjust the functional levels accordingly. For lab use, your current settings are ideal.

<div style="text-align: center">⁂</div>

[^4_1]: https://serveracademy.com/courses/active-directory-identity-with-windows-server/promote-the-server-to-a-domain-controller/

[^4_2]: https://www.manageengine.com/log-management/cyber-security/promote-server-to-domain-controller-guide.html

[^4_3]: https://learn.microsoft.com/en-au/answers/questions/1867585/adding-windows-server-2022-as-a-domain-controller

[^4_4]: https://www.youtube.com/watch?v=97nVgIQww-I

[^4_5]: https://www.techtarget.com/searchwindowsserver/answer/How-to-deploy-a-Windows-Server-2016-domain-controller

[^4_6]: https://www.youtube.com/watch?v=_wUTPuLbTYI

[^4_7]: https://petri.com/windows-server-2022-as-a-domain-controller/

[^4_8]: https://infrasos.com/how-to-setup-active-directory-on-windows-server-2022/

