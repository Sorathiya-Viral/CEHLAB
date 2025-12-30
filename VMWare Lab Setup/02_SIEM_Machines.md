# Ubuntu Server as Wazuh SIEM

## Download, Install & Config Wazuh indexer

1. SSL Certificate creation

    - Download the `wazuh-certs-tool.sh` script and the `config.yml` configuration file
        
        ```bash
        curl -sO https://packages.wazuh.com/4.14/wazuh-certs-tool.sh
        curl -sO https://packages.wazuh.com/4.14/config.yml
        ```

    - Edit ./config.yml and replace the node names and IP values with the corresponding names and IP addresses

        ```yml
        nodes:
        # Wazuh indexer nodes
        indexer:
            - name: ubuntu-server
            ip: "10.10.2.24"
            #- name: node-2
            #  ip: "<indexer-node-ip>"

        # Wazuh server nodes
        # If there is more than one Wazuh server
        # node, each one must have a node_type
        server:
            - name: ubuntu-server
            ip: "10.10.2.24"
            #  node_type: master
            #- name: wazuh-2
            #  ip: "<wazuh-manager-ip>"
            #  node_type: worker

        # Wazuh dashboard nodes
        dashboard:
            - name: ubuntu-server
            ip: "10.10.2.24"

        ```

    - Run ./wazuh-certs-tool.sh to create the certificates

        ```bash
        bash ./wazuh-certs-tool.sh -A
        ```

    - Compress all the necessary files

        ```bash
        tar -cvf ./wazuh-certificates.tar -C ./wazuh-certificates/ .
        rm -rf ./wazuh-certificates
        ```
        
    - Copy the wazuh-certificates.tar file to all the nodes, including the Wazuh indexer, Wazuh server, and Wazuh dashboard nodes. This can be done by using the `scp` utility.

2. Wazuh indexer nodes installation

    - Installing package dependencies : `apt-get install debconf adduser procps`
    - Adding the Wazuh repository

        ```bash
        # Install the following packages if missing.
        apt-get install gnupg apt-transport-https
        # Install the GPG key.
        curl -s https://packages.wazuh.com/key/GPG-KEY-WAZUH | gpg --no-default-keyring --keyring gnupg-ring:/usr/share/keyrings/wazuh.gpg --import && chmod 644 /usr/share/keyrings/wazuh.gpg
        # Add the repository.
        echo "deb [signed-by=/usr/share/keyrings/wazuh.gpg] https://packages.wazuh.com/4.x/apt/ stable main" | tee -a /etc/apt/sources.list.d/wazuh.list
        # Update the packages information.
        apt-get updat
        # Install the Wazuh indexer package.
        apt-get -y install wazuh-indexer
        ```

3. Configuring the Wazuh indexer

    - Edit `/etc/wazuh-indexer/opensearch.yml` and replace the following values....

        + `network.host`: Sets the address of this node for both HTTP and transport traffic. The node will bind to this address and use it as its publish address. Accepts an IP address or a hostname.Use the same node address set in config.yml to create the SSL certificates.

        + `node.name`: Name of the Wazuh indexer node as defined in the config.yml file. For example, node-1.
        + `cluster.initial_master_nodes`: List of the names of the master-eligible nodes. These names are defined in the config.yml file. Uncomment the node-2 and node-3 lines, change the names, or add more lines, according to your config.yml definitions.

            ```yml
            cluster.initial_master_nodes:
            - "node-1"
            - "node-2"
            - "node-3"
            ```
        + discovery.seed_hosts: List of the addresses of the master-eligible nodes. Each element can be either an IP address or a hostname. You may leave this setting commented if you are configuring the Wazuh indexer as a single node. For multi-node configurations, uncomment this setting and set the IP addresses of each master-eligible node.

            ```yml
            discovery.seed_hosts:
            - "10.0.0.1"
            - "10.0.0.2"
            - "10.0.0.3"
            ```
        
        + `plugins.security.nodes_dn`: List of the Distinguished Names of the certificates of all the Wazuh indexer cluster nodes. Uncomment the lines for node-2 and node-3 and change the common names (CN) and values according to your settings and your config.yml definitions.

            ```yml
            plugins.security.nodes_dn:
            - "CN=node-1,OU=Wazuh,O=Wazuh,L=California,C=US"
            - "CN=node-2,OU=Wazuh,O=Wazuh,L=California,C=US"
            - "CN=node-3,OU=Wazuh,O=Wazuh,L=California,C=US"
            ```

    > Note Firewalls can block communication between Wazuh components on different hosts. Refer to the Required ports section and ensure the necessary ports are open.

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

4. Deploying certificates

    > Note Make sure that a copy of wazuh-certificates.tar, created in the previous stage of the installation process, is placed in your working directory
    
    - Run the following commands, replacing `<INDEXER_NODE_NAME>` with the name of the Wazuh indexer node you are configuring as defined in `config.yml`

        `NODE_NAME=<INDEXER_NODE_NAME>`

        ```bash
        mkdir /etc/wazuh-indexer/certs
        tar -xf ./wazuh-certificates.tar -C /etc/wazuh-indexer/certs/ ./$NODE_NAME.pem ./$NODE_NAME-key.pem ./admin.pem ./admin-key.pem ./root-ca.pem
        mv -n /etc/wazuh-indexer/certs/$NODE_NAME.pem /etc/wazuh-indexer/certs/indexer.pem
        mv -n /etc/wazuh-indexer/certs/$NODE_NAME-key.pem /etc/wazuh-indexer/certs/indexer-key.pem
        chmod 500 /etc/wazuh-indexer/certs
        chmod 400 /etc/wazuh-indexer/certs/*
        chown -R wazuh-indexer:wazuh-indexer /etc/wazuh-indexer/certs
        ```

    - Recommended action: If no other Wazuh components will be installed on this node, run the following command to remove the `wazuh-certificates.tar` file.

        `rm -f ./wazuh-certificates.tar`

    > Note For Wazuh indexer installation on hardened endpoints with noexec flag on the /tmp directory, additional setup is required. See the Wazuh indexer configuration on hardened endpoints section for necessary configuration.

5. Starting the service

    - Enable and start the Wazuh indexer service

        ```bash
        systemctl daemon-reload
        systemctl enable wazuh-indexer
        systemctl start wazuh-indexer
        ```

6. Disable Wazuh updates

    - We recommend disabling the Wazuh package repositories after installing all components on this server to prevent accidental upgrades
    - Execute the following command only after completing all installations:

        ```bash
        sed -i "s/^deb /#deb /" /etc/apt/sources.list.d/wazuh.list
        apt update
        ```

7. Cluster initialization

    - The final stage of installing the Wazuh indexer single-node or multi-node cluster consists of running the security admin script.
    - Run the Wazuh indexer indexer-security-init.sh script on any Wazuh indexer node to load the new certificates information and start the single-node or multi-node cluster.

        `/usr/share/wazuh-indexer/bin/indexer-security-init.sh`

    > Note You only have to initialize the cluster once, there is no need to run this command on every node.

    - Testing the cluster installation

        + Run the following commands to confirm that the installation is successful. Replace `<WAZUH_INDEXER_IP_ADDRESS>` with the IP address of the Wazuh indexer and enter admin as the password when prompted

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

        + Run the following command to check if the cluster is working correctly. Replace `<WAZUH_INDEXER_IP_ADDRESS>` with the IP address of the Wazuh indexer and enter admin as the password when prompted

            ```bash
            curl -k -u admin https://<WAZUH_INDEXER_IP_ADDRESS>:9200/_cat/nodes?v
            ```

            | ip              | heap.percent | ram.percent | cpu | load_1m | load_5m | load_15m | node.role | node.roles                               | cluster_manager | name   |
            | --------------- | ------------ | ----------- | --- | ------- | ------- | -------- | --------- | ---------------------------------------- | --------------- | ------ |
            | 192.168.107.240 | 19           | 94          | 4   | 0.22    | 0.21    | 0.20     | dimr      | data,ingest,master,remote_cluster_client | *               | node-1 |

