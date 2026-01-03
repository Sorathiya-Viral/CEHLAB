# Ubuntu Server as Wazuh SIEM

| Details               | Values                |
| :-------------------- | :-------------------- |
| Server name           | ubuntu-server         |
| Username              | ubuntu-server         |
| Password              | Pa$$w0rd              |
| IP address            | 10.10.2.24            |
| Subnet mask           | 255.255.255.0         |
| Default gateway       | 10.10.2.2             |
| Preferred DNS server  | 10.10.2.2, 8.8.8.8    |
| Disk Space            | >= 80.0 GB            |
| Ram                   | >= 4.0 GB             |

## Download, Install & Config Wazuh indexer

1. **SSL certificate creation**

    - Download the `wazuh-certs-tool.sh` script and the `config.yml` configuration file
        
        ```bash
        curl -sO https://packages.wazuh.com/4.14/wazuh-certs-tool.sh
        curl -sO https://packages.wazuh.com/4.14/config.yml
        ```

    - Edit `./config.yml` and replace the node names and IP values with the corresponding names and IP addresses

        ```yml
        nodes:
            # Wazuh indexer nodes
            indexer:
                - name: ubuntu-server-indexer
                ip: "10.10.2.24"
                #- name: node-2
                #  ip: "<indexer-node-ip>"

            # Wazuh server nodes
            # If there is more than one Wazuh server
            # node, each one must have a node_type
            server:
                - name: ubuntu-server-manager
                ip: "10.10.2.24"
                #  node_type: master
                #- name: wazuh-2
                #  ip: "<wazuh-manager-ip>"
                #  node_type: worker

            # Wazuh dashboard nodes
            dashboard:
                - name: ubuntu-server-dashboard
                ip: "10.10.2.24"

        ```

    - Run `./wazuh-certs-tool.sh` to create the certificates

        ```bash
        bash ./wazuh-certs-tool.sh -A
        ```

    - Compress all the necessary files

        ```bash
        tar -cvf ./wazuh-certificates.tar -C ./wazuh-certificates/ .
        rm -rf ./wazuh-certificates
        ```
        
    - Copy the `wazuh-certificates.tar` file to all the nodes, including the Wazuh indexer, Wazuh server, and Wazuh dashboard nodes. This can be done by using the `scp` utility.


2. **Wazuh indexer nodes installation**

    - Installing package dependencies : `sudo apt-get install debconf adduser procps gnupg apt-transport-https`
    - Adding the Wazuh repository

        ```bash
        # Install the GPG key.
        curl -s https://packages.wazuh.com/key/GPG-KEY-WAZUH | sudo gpg --no-default-keyring --keyring gnupg-ring:/usr/share/keyrings/wazuh.gpg --import && sudo chmod 644 /usr/share/keyrings/wazuh.gpg
            
        # Add the repository.
        echo "deb [signed-by=/usr/share/keyrings/wazuh.gpg] https://packages.wazuh.com/4.x/apt/ stable main" | sudo tee -a /etc/apt/sources.list.d/wazuh.list
            
        # Update the packages information.
        apt-get update
            
        # Install the Wazuh indexer package.
        apt-get -y install wazuh-indexer

        # Add current user to group wazuh-indexer then only we can access config files and directories 
        sudo usermod -aG wazuh-indexer "$USER"
        ```

3. **Configuring the Wazuh indexer by editing `/etc/wazuh-indexer/opensearch.yml`**

    - `network.host`: Sets the address of this node for both HTTP and transport traffic. The node will bind to this address and use it as its publish address. Accepts an IP address or a hostname. Use the same node address set in `config.yml` to create the SSL certificates.

    - `node.name`: Name of the Wazuh indexer node as defined in the `config.yml` file
    - `cluster.initial_master_nodes`: List of the names of the master-eligible nodes. These names are defined in the `config.yml` file. Uncomment the node-2 and node-3 lines, change the names, or add more lines, according to your `config.yml` definitions.
    
        ```yml
        cluster.initial_master_nodes:
        "node-1"
        "node-2"
        "node-3"
        ```
        
    - `discovery.seed_hosts`: List of the addresses of the master-eligible nodes. Each element can be either an IP address or a hostname. You may leave this setting commented if you are configuring the Wazuh indexer as a single node. For multi-node configurations, uncomment this setting and set the IP addresses of each master-eligible node.

        ```yml
        discovery.seed_hosts:
        "10.0.0.1"
        "10.0.0.2"
        "10.0.0.3"
        ```
        
    - `plugins.security.nodes_dn`: List of the Distinguished Names of the certificates of all the Wazuh indexer cluster nodes. Uncomment the lines for node-2 and node-3 and change the common names (CN) and values according to your settings and your `config.yml` definitions.

        + If want to see details that generated certificates going to use then do run following..

            ```bash
            mkdir -p /tmp/wazuh-certs
            tar -xvf ./wazuh-certificates.tar -C /tmp/wazuh-certs

            for f in /tmp/wazuh-certs/*.pem; do
                printf "\n== %s ==\n" "$(basename "$f")"
                openssl x509 -in "$f" -noout -subject -dates
            done

            # Following prints details that you want
            # After confirm details clear extraction
            rm -rf /tmp/wazuh-certs
            ```
        
        ```yml
        plugins.security.nodes_dn:
        "CN=node-1,OU=Wazuh,O=Wazuh,L=California,C=US"
        "CN=node-2,OU=Wazuh,O=Wazuh,L=California,C=US"
        "CN=node-3,OU=Wazuh,O=Wazuh,L=California,C=US"
        ```
    
    <br>

    > **Note** : Firewalls can block communication between Wazuh components on different hosts. Refer to the Required ports section and ensure the necessary ports are open as below ..

    | Component       | Port      | Protocol       | Purpose                                        |
    | --------------- | --------- | -------------- | ---------------------------------------------- |
    | Wazuh server    | 1514      | TCP (default)  | Agent connection service                       |
    |                 | 1514      | UDP (optional) | Agent connection service (disabled by default) |
    |                 | 1515      | TCP            | Agent enrollment service                       |
    |                 | 1516      | TCP            | Wazuh cluster daemon                           |
    |                 | 514       | UDP (default)  | Wazuh Syslog collector (disabled by default)   |
    |                 | 514       | TCP (optional) | Wazuh Syslog collector (disabled by default)   |
    |                 | 55000     | TCP            | Wazuh server RESTful API                       |
    | Wazuh indexer   | 9200      | TCP            | Wazuh indexer RESTful API                      |
    |                 | 9300-9400 | TCP            | Wazuh indexer cluster communication            |
    | Wazuh dashboard | 443       | TCP            | Wazuh web user interface                       |


4. **Deploying certificates**

    - Run the following commands, replacing `<INDEXER_NODE_NAME>` with the name of the Wazuh indexer node you are configuring as defined in `config.yml`

        ```bash
        NODE_NAME=<INDEXER_NODE_NAME>
        sudo mkdir /etc/wazuh-indexer/certs
        sudo tar -xf ./wazuh-certificates.tar -C /etc/wazuh-indexer/certs/ ./$NODE_NAME.pem ./$NODE_NAME-key.pem ./admin.pem ./admin-key.pem ./root-ca.pem
        sudo mv -n /etc/wazuh-indexer/certs/$NODE_NAME.pem /etc/wazuh-indexer/certs/indexer.pem
        sudo mv -n /etc/wazuh-indexer/certs/$NODE_NAME-key.pem /etc/wazuh-indexer/certs/indexer-key.pem
        chmod 400 /etc/wazuh-indexer/certs/*
        sudo chmod 500 /etc/wazuh-indexer/certs
        sudo chown -R wazuh-indexer:wazuh-indexer /etc/wazuh-indexer/certs
        ```

    - Recommended action: If no other Wazuh components will be installed on this node, run `rm -f ./wazuh-certificates.tar` to remove the `wazuh-certificates.tar` file

    > **Note** : Make sure that a copy of wazuh-certificates.tar, created in the previous stage of the installation process, is placed in your working directory

    > **Note** : For Wazuh indexer installation on hardened endpoints with noexec flag on the /tmp directory, additional setup is required. See the Wazuh indexer configuration on hardened endpoints section for necessary configuration.


5. **Starting the service**

    ```bash
    # Enable and start the Wazuh indexer service
    sudo systemctl daemon-reload
    sudo systemctl enable wazuh-indexer
    sudo systemctl start wazuh-indexer
    ```

6. **Disable Wazuh updates**

    - Disabling the Wazuh package repositories after installing all components on this server to prevent accidental upgrades by executing the following command only after completing all installations...
    
        ```bash
        sed -i "s/^deb /#deb /" /etc/apt/sources.list.d/wazuh.list
        apt update
        ```

7. **Cluster initialization**

    - The final stage of installing the Wazuh indexer single-node or multi-node cluster consists of running the security admin script
    - Run the Wazuh indexer `indexer-security-init.sh` script on any Wazuh indexer node to load the new certificates information and start the single-node or multi-node cluster
    - We only have to initialize the cluster once, there is no need to run this command on every node

        `sudo /usr/share/wazuh-indexer/bin/indexer-security-init.sh`

8. **Testing the cluster installation**

    - Run the following commands to confirm that the installation is successful. Replace `<WAZUH_INDEXER_IP_ADDRESS>` with the IP address of the Wazuh indexer and enter admin as the password when prompted

        ```bash
        curl -k -u admin https://<WAZUH_INDEXER_IP_ADDRESS>:9200
        ```

        ```json
        // Output
        {
        "name" : "node-1",
        "cluster_name" : "wazuh-cluster",
        "cluster_uuid" : "095jEW-oRJSFKLz5wmo5PA",
        "version" : {
            "number" : "7.10.2",
            "build_type" : "rpm",
            "build_hash" : "db90a415ff2fd428b4f7b3f800a51dc229287cb4",
            "build_date" : "2023-06-03T06:24:25.112415503Z",
            "build_snapshot" : false,
            "lucene_version" : "9.6.0",
            "minimum_wire_compatibility_version" : "7.10.0",
            "minimum_index_compatibility_version" : "7.0.0"
        },
        "tagline" : "The OpenSearch Project: https://opensearch.org/"
        }
        ```

    - Run the following command to check if the cluster is working correctly. Replace `<WAZUH_INDEXER_IP_ADDRESS>` with the IP address of the Wazuh indexer and enter admin as the password when prompted

        ```bash
        curl -k -u admin https://<WAZUH_INDEXER_IP_ADDRESS>:9200/_cat/nodes?v
        ```

        | ip            | heap.percent | ram.percent | cpu | load_1m | load_5m | load_15m | node.role | node.roles                               | cluster_manager | name   |
        | --------------| ------------ | ----------- | --- | ------- | ------- | -------- | --------- | ---------------------------------------- | --------------- | ------ |
        | 10.10.2.24    | 19           | 94          | 4   | 0.22    | 0.21    | 0.20     | dimr      | data,ingest,master,remote_cluster_client | *               | node-1 |





## Download, Install & Config Wazuh server

1. **Adding the Wazuh repository** : Skip if already done in/for Wazuh indexer
2. **Installing the Wazuh manager** : `sudo apt-get -y install wazuh-manager`
3. **Installing Filebeat** : `sudo apt-get -y install filebeat`

4. **Configuring Filebeat**

    - Download the preconfigured Filebeat configuration file

        ```bash
        curl -so /etc/filebeat/filebeat.yml https://packages.wazuh.com/4.14/tpl/wazuh/filebeat/filebeat.yml
        ```
    
    - Edit the `/etc/filebeat/filebeat.yml` configuration file and replace the following value...

        + `hosts` : The list of Wazuh indexer nodes to connect to. You can use either IP addresses or hostnames. By default, the host is set to localhost `hosts: ["127.0.0.1:9200"]`. Replace your Wazuh indexer IP address accordingly.

        + If you have more than one Wazuh indexer node, you can separate the addresses using commas. For example, `hosts: ["10.0.0.1:9200", "10.0.0.2:9200", "10.0.0.3:9200"]`

            ```yml
            output.elasticsearch:
            hosts: ["10.10.2.24:9200"]
            ```

    - Create a Filebeat keystore to securely store authentication credentials : `sudo filebeat keystore create`

    - Add the default username and password `admin`:`admin` to the secrets keystore

        ```bash
        echo admin | sudo filebeat keystore add username --stdin --force
        echo admin | sudo filebeat keystore add password --stdin --force
        ```
    
    - Download the alerts template for the Wazuh indexer

        ```bash
        sudo curl -so /etc/filebeat/wazuh-template.json https://raw.githubusercontent.com/wazuh/wazuh/v4.14.1/extensions/elasticsearch/7.x/wazuh-template.json
        sudo chmod go+r /etc/filebeat/wazuh-template.json
        ```

    - Install the Wazuh module for Filebeat

        ```bash
        curl -s https://packages.wazuh.com/4.x/filebeat/wazuh-filebeat-0.4.tar.gz | sudo tar -xvz -C /usr/share/filebeat/module
        ```

5. **Deploying certificates**

    - Replace `<SERVER_NODE_NAME>` with your Wazuh server node certificate name, the same one used in `config.yml` when creating the certificates. Then, move the certificates to their corresponding location.

        ```bash
        NODE_NAME=<SERVER_NODE_NAME>
        sudo mkdir /etc/filebeat/certs
        sudo tar -xf ./wazuh-certificates.tar -C /etc/filebeat/certs/ ./$NODE_NAME.pem ./$NODE_NAME-key.pem ./root-ca.pem
        sudo mv -n /etc/filebeat/certs/$NODE_NAME.pem /etc/filebeat/certs/filebeat.pem
        sudo mv -n /etc/filebeat/certs/$NODE_NAME-key.pem /etc/filebeat/certs/filebeat-key.pem
        sudo chmod 400 /etc/filebeat/certs/*
        sudo chmod 500 /etc/filebeat/certs
        sudo chown -R root:root /etc/filebeat/certs
        ```

    > **Note** : Make sure that a copy of the `wazuh-certificates.tar` file, created during the initial configuration step, is placed in your working directory


6. **Configuring the Wazuh indexer connection**

    - Save the Wazuh indexer username and password into the Wazuh manager keystore using the wazuh-keystore tool. Replace `<WAZUH_INDEXER_USERNAME>` and `<WAZUH_INDEXER_PASSWORD>` with the Wazuh indexer username and password..

        ```bash
        echo '<INDEXER_USERNAME>' | sudo /var/ossec/bin/wazuh-keystore -f indexer -k username
        echo '<INDEXER_PASSWORD>' | sudo /var/ossec/bin/wazuh-keystore -f indexer -k password
        ```

    - The default step-by-step installation credentials are `admin`:`admin`

    - Edit `/var/ossec/etc/ossec.conf` to configure the indexer connection

        + By default, the indexer settings have one host configured. It's set to 0.0.0.0 as highlighted below.

            ```xml
            <indexer>
            <enabled>yes</enabled>
            <hosts>
                <host>https://0.0.0.0:9200</host>
            </hosts>
            <ssl>
                <certificate_authorities>
                <ca>/etc/filebeat/certs/root-ca.pem</ca>
                </certificate_authorities>
                <certificate>/etc/filebeat/certs/filebeat.pem</certificate>
                <key>/etc/filebeat/certs/filebeat-key.pem</key>
            </ssl>
            </indexer>
            ```

        + Replace `0.0.0.0` with your Wazuh indexer node IP address or hostname. You can find this value in the Filebeat config file `/etc/filebeat/filebeat.yml`


        + Ensure the Filebeat certificate and key name match the certificate files in `/etc/filebeat/certs`

    - If you are running a Wazuh indexer cluster infrastructure, add a <host> entry for each one of your nodes. For example, in a two-node configuration..

        ```xml
        <hosts>
            <host>https://10.0.0.1:9200</host>
            <host>https://10.0.0.2:9200</host>
        </hosts>
        ```

    - The Wazuh server prioritizes reporting to the first Wazuh indexer node in the list. It switches to the next node in case it is not available.

    > **Note** : You can skip this step if you are not going to use the vulnerability detection capability.


7. **Starting the Wazuh manager, Filebeat & Verify the Wazuh manager, Filebeat status**

    ```bash
    sudo systemctl daemon-reload
    sudo systemctl enable wazuh-manager
    sudo systemctl start wazuh-manager
    sudo systemctl enable filebeat
    sudo systemctl start filebeat
    sudo systemctl status filebeat
    sudo systemctl status wazuh-manager
    sudo systemctl status wazuh-indexer
    ```

8. **Verify that Filebeat is successfully installed**

    `filebeat test output`

    ```text
    // Output
    elasticsearch: https://127.0.0.1:9200...
    parse url... OK
    connection...
        parse host... OK
        dns lookup... OK
        addresses: 127.0.0.1
        dial up... OK
    TLS...
        security: server's certificate chain verification is enabled
        handshake... OK
        TLS version: TLSv1.3
        dial up... OK
    talk to server... OK
    version: 7.10.2
    ```

10. Your Wazuh server node is now successfully installed. Repeat this stage of the installation process for every Wazuh server node in your Wazuh cluster, then proceed with configuring the Wazuh cluster. If you want a Wazuh server single-node cluster, everything is set and you can proceed directly with Installing the Wazuh dashboard step by step.

11. **Cluster configuration for multi-node deployment**

    - Configuring the Wazuh server master node
        
        + Edit the following settings in the `/var/ossec/etc/ossec.conf` file and configure the necessary parameters...

            ```xml
            <cluster>
            <name>wazuh</name>
            <node_name>master-node</node_name>
            <node_type>master</node_type>
            <key>c98b62a9b6169ac5f67dae55ae4a9088</key>
            <port>1516</port>
            <bind_addr>0.0.0.0</bind_addr>
            <nodes>
                <node><WAZUH_MASTER_ADDRESS></node>
            </nodes>
            <hidden>no</hidden>
            <disabled>no</disabled>
            </cluster>
            ```

        + Parameters to be configured..

            | Field     | Description                                                                                                                                       |
            |-----------|---------------------------------------------------------------------------------------------------------------------------------------------------|
            | name      | It indicates the name of the cluster                                                                                                              |
            | node_name | It indicates the name of the current node                                                                                                         |
            | node_type | It specifies the role of the node. It has to be set to master                                                                                     |
            | key       | Key that is used to encrypt communication between cluster nodes must be 32 characters long and same. Get : `openssl rand -hex 16`                 |
            | port      | It indicates the destination port for cluster communication                                                                                       |
            | bind_addr | It is the network IP to which the node is bound to listen for incoming requests (0.0.0.0 for any IP)                                              |
            | nodes     | It is the address of the master node and can be either an IP or a DNS. This parameter must be specified in all nodes, including the master.       |
            | hidden    | It shows or hides the cluster information in the generated alerts                                                                                 |
            | disabled  | It indicates whether the node is enabled or disabled in the cluster. This option must be set to no.                                               |
        
        + Restart the Wazuh manager : `sudo systemctl restart wazuh-manager`


    - Configuring the Wazuh server worker nodes (Repeat for every Wazuh server worker node in your cluster)

        + Editing the following settings in the `/var/ossec/etc/ossec.conf` file and configure the necessary parameters..

            ```xml
            <cluster>
                <name>wazuh</name>
                <node_name>worker-node</node_name>
                <node_type>worker</node_type>
                <key>c98b62a9b6169ac5f67dae55ae4a9088</key>
                <port>1516</port>
                <bind_addr>0.0.0.0</bind_addr>
                <nodes>
                    <node><WAZUH_MASTER_ADDRESS></node>
                </nodes>
                <hidden>no</hidden>
                <disabled>no</disabled>
            </cluster>
            ```

        + Parameters to be configured..

            | Field     | Description                                                                                   |
            |-----------|-----------------------------------------------------------------------------------------------|
            | name      | It indicates the name of the cluster                                                          |
            | node_name | It indicates the name of the current node. Each node of the cluster must have a unique name.  |
            | node_type | It specifies the role of the node. It has to be set to worker                                 |
            | key       | The key created previously for the master node. It has to be the same for all the nodes.      |
            | nodes     | It has to contain the address of the master node and can be either an IP or a DNS             |
            | disabled  | It indicates whether the node is enabled or disabled in the cluster. It has to be set to no.  |
        
        + Restart the Wazuh manager : `sudo systemctl restart wazuh-manager`


12. **Testing Wazuh server cluster**

    ```bash
    /var/ossec/bin/cluster_control -l

     NAME         TYPE    VERSION  ADDRESS
     master-node  master  4.12.0   10.10.2.24
     worker-node1 worker  4.12.0   10.10.2.48
     worker-node2 worker  4.12.0   10.10.2.96
    ```




## Download, Install & Config Wazuh Dashboard

1. **Install package dependencies** : `sudo apt-get install debhelper tar curl libcap2-bin #debhelper version 9 or later`
2. **Adding the Wazuh repository** : Skip if already done in/for Wazuh indexer or server manager
3. **Installing the Wazuh Dashboard** : `sudo apt-get -y install wazuh-dashboard`

4. **Configuring the Wazuh dashboard by editing `/etc/wazuh-dashboard/opensearch_dashboards.yml`**

    - `server.host` : This setting specifies the host of the Wazuh dashboard server. To allow remote users to connect, set the value to the IP address or DNS name of the Wazuh dashboard server. The value `0.0.0.0` will accept all the available IP addresses of the host.

    - `opensearch.hosts` : The URLs of the Wazuh indexer instances to use for all your queries. The Wazuh dashboard can be configured to connect to multiple Wazuh indexer nodes in the same cluster. The addresses of the nodes can be separated by commas. For example, `["https://10.0.0.2:9200", "https://10.0.0.3:9200","https://10.0.0.4:9200"]`

        ```text
        server.host: 0.0.0.0
        server.port: 443
        opensearch.hosts: https://localhost:9200
        opensearch.ssl.verificationMode: certificate
        ```

5. **Deploying certificates**

    - Replace `<DASHBOARD_NODE_NAME>` with your Wazuh dashboard node name, the same one used in `config.yml` to create the certificates, and move the certificates to their corresponding location.

        ```bash
        NODE_NAME=<DASHBOARD_NODE_NAME>
        sudo mkdir /etc/wazuh-dashboard/certs
        sudo tar -xf ./wazuh-certificates.tar -C /etc/wazuh-dashboard/certs/ ./$NODE_NAME.pem ./$NODE_NAME-key.pem ./root-ca.pem
        sudo mv -n /etc/wazuh-dashboard/certs/$NODE_NAME.pem /etc/wazuh-dashboard/certs/dashboard.pem
        sudo mv -n /etc/wazuh-dashboard/certs/$NODE_NAME-key.pem /etc/wazuh-dashboard/certs/dashboard-key.pem
        sudo chmod 400 /etc/wazuh-dashboard/certs/*
        sudo chmod 500 /etc/wazuh-dashboard/certs
        sudo chown -R wazuh-dashboard:wazuh-dashboard /etc/wazuh-dashboard/certs
        ```

    > Note Make sure that a copy of the wazuh-certificates.tar file, created during the initial configuration step, is placed in your working directory.

6. **Start the Wazuh dashboard**

    ```bash
    sudo systemctl daemon-reload
    sudo systemctl enable wazuh-dashboard
    sudo systemctl start wazuh-dashboard
    sudo systemctl status wazuh-dashboard
    ```

    - Edit the `/usr/share/wazuh-dashboard/data/wazuh/config/wazuh.yml` file and replace `<WAZUH_SERVER_IP_ADDRESS>` with the IP address or hostname of the Wazuh server master node

        ```yml
        hosts:
            default:
                url: https://<WAZUH_SERVER_IP_ADDRESS>
                port: 55000
                username: wazuh-wui
                password: wazuh-wui
                run_as: false
        ```


    - Access the Wazuh web interface with your admin user credentials. This is the default administrator account for the Wazuh indexer and it allows you to access the Wazuh dashboard.

        + URL       : `https://<WAZUH_DASHBOARD_IP_ADDRESS>`
        + Username  : `admin`
        + Password  : `admin`


    - When you access the Wazuh dashboard for the first time, the browser shows a warning message stating that the certificate was not issued by a trusted authority. An exception can be added in the advanced options of the web browser. For increased security, the root-ca.pem file previously generated can be imported to the certificate manager of the browser. Alternatively, you can configure a certificate from a trusted authority.

7. Securing your Wazuh installation

    - For All-in-one deployment follow the instructions to change the default passwords for both the Wazuh API and the Wazuh indexer users

        ```bash
        sudo /usr/share/wazuh-indexer/plugins/opensearch-security/tools/wazuh-passwords-tool.sh --api --change-all --admin-user wazuh --admin-password wazuh

        INFO: The password for user admin is yWOzmNA.?Aoc+rQfDBcF71KZp?1xd7IO
        INFO: The password for user kibanaserver is nUa+66zY.eDF*2rRl5GKdgLxvgYQA+wo
        INFO: The password for user kibanaro is 0jHq.4i*VAgclnqFiXvZ5gtQq1D5LCcL
        INFO: The password for user logstash is hWW6U45rPoCT?oR.r.Baw2qaWz2iH8Ml
        INFO: The password for user readall is PNt5K+FpKDMO2TlxJ6Opb2D0mYl*I7FQ
        INFO: The password for user snapshotrestore is +GGz2noZZr2qVUK7xbtqjUup049tvLq.
        WARNING: Wazuh indexer passwords changed. Remember to update the password in the Wazuh dashboard and Filebeat nodes if necessary, and restart the services.
        INFO: The password for Wazuh API user wazuh is JYWz5Zdb3Yq+uOzOPyUU4oat0n60VmWI
        INFO: The password for Wazuh API user wazuh-wui is +fLddaCiZePxh24*?jC0nyNmgMGCKE+2
        INFO: Updated wazuh-wui user password in wazuh dashboard. Remember to restart the service.
        ```




## Download, Install & Config Wazuh Agent

1. **Linux**

    - Add the Wazuh repository
    - Deploy a Wazuh agent by following command and replace IP with actuall Wauzuh manager IP

        `WAZUH_MANAGER="10.10.2.24" apt-get install wazuh-agent`

    - Start Wazuh Agent
    
        ```bash
        systemctl daemon-reload
        systemctl enable wazuh-agent
        systemctl start wazuh-agent
        ```
    - Disable Wazuh updates

2. **Windows**

    - Download windows installer from `https://packages.wazuh.com/4.x/windows/wazuh-agent-4.14.1-1.msi`
    - Using CMD

        ```batch
        wazuh-agent-4.14.1-1.msi /q WAZUH_MANAGER="10.0.0.2"
        NET START WazuhSvc
        ```

    - Using PowerShell

        ```ps1
        .\wazuh-agent-4.14.1-1.msi /q WAZUH_MANAGER="10.0.0.2"
        Start-Service wazuhsvc
        ```

    - By default, all agent files are stored in C:\Program Files (x86)\ossec-agent after the installation