# Introduction to ethical hacking

1. Information security concepts

    - Elements of information security - Confidentiality, Integrity, Availability, Authenticity, Not-repudiation
    - Information security attacks - Motives, Goals, Objectives

        + Attack = Motives (Goals) + Method (TTPs) + Vulnerability
    
    - TTPs = Tactics, Techniques & Procedures
    
    - Vulnerabilities
            
        1. Technological vulnerabilities - TCP/IP protocol, Operating systems, Network devices vulnerabilities
        2. Configuration vulnerabilities - User account & system account vulnerabilities, Internet service & network devices misconfiguration, Default password and settings

    - Classification of attacks - Passive, Active, Close-in, Insider, Distribution attacks

    - Information warfare - Martin Libicki (Command and control , Intelligence-based, Electronic, Psychological, Hacker, Economic, Cyberwarfare)

        1. Defensive warfare strategies - Prevention, Deterrence, Alerts, Detection, Emergency preparedness, Response
        2. Offensive warfare strategies - Web application & web server attacks, Malware attacks, MITM attacks, System hacking
        
2. Hacking concepts & different hacker classes

    - What is hacking ?
    - Who is hacker ?

    - Types of hackers

        1. Script Kiddies
        2. White Hat
        3. Gray Hat
        4. Black Hat
        5. Blue Hat
        6. Red Hat
        7. Green Hat
        8. Hacktivist
        9. State-Sponsered Hackers/Groups
        10. Cyber Terrorists
        11. Corporate/Industrial Spies

3. Ethical hacking concepts & Scope

    - What is ethical hacking ?
    - Why ethical hacking is necessary ?

    - Scope & limitations of ethical hacking
    - Skills of ethical hacker - Technical, Non-technical

    - Ai-driven ethical hacking

        + Benefits - Efficiency, Accuracy, Scalability, Cost-effectiveness
    
    - How Ai-driven ethical hacking helps ethical hacker ?
    
    - Myth = Ai will replace ethical hackers !

    - ChatGPT powered Ai tools

        + ShellGPT
        + ThreatGPT
        + XploitGPT
        + AutoGPT
        + WormGPT
        + ChatGPT + DAN Prompts
        + FreedomGPT
        + FraudGPT
        + ChaosGPT
        + PoisonGPT
        + HackerGPT
        + BurpGPT
        + BugBountyGPT
        + PentestGPT
        + GPT White Hack
        + CybGPT
        + BugHunterGPT
        + Hacking APIs GPT
        + H4ckGPT
        + HackerNewsGPT
        + Ethical Hacker GPT
        + GP(en)T(ester)

        + Cobalt Strike
        + Penligent
        + DarkBERT
        + PenTest++
        + Darktrace
        + IBM Watson
        + Cybereason
        + AI-Hunter
        + Elastic Security
        + Semgrep
        + Black Duck

4. Ethical hacking methodologies & frameworks

    - CEH ethical hacking framework

        1. Phase 1 - Reconnaissance
        2. Phase 2 - Vulnerability Scanning
        3. Phase 3 - Gaining Access
        4. Phase 4 - Maintaining Access
        5. Phase 5 - Clearing Tracks
    
    - Cyber kill chain methodology

        1. Reconnaissance
        2. Weaponization
        3. Delivery
        4. Exploitation
        5. Installation
        6. Command and control
        7. Actions on objectives
    
    - Adversary behavioral identification

        + Internal reconnaissance
        + Use of powershell
        + Unspecified proxy activities
        + Use of CMD
        + HTTP user agent
        + Command and control server
        + Use of DNS-tunneling
        + Use of web-shell
        + Data staging
    
    - Indicators of compromises - Email, Network, Host-based, Behavioral indicators

    - MITRE ATT&CK framework

        + Pre-ATT&CK

            1. Reconnaissance
            2. Weaponization

        + Enterprise-ATT&CK

            3. Deliver
            4. Exploit
            5. Control
            6. Execute
            7. Maintain

    - Diamond model of intrusion analysis

        + Adversary = WHO
        + Victim = WHERE
        + Capability = HOW
        + Infrastructure = WHAT

        + Meta-features

            - Timestamp
            - Phase
            - Result
            - Direction
            - Methodology
            - Resources
        
        + Extended-Model

            - Social-political meta-features
            - Technology meta-features

5. Information security controls

    - Information assurance - Assurance of CIAA
    
    - Continual/Adaptive security strategy

        + Protection

            - Defense-in-depth

        + Detection

            - Continuous threat monitoring
            - Security operation center
            - SIEM, SOAR, EDR, XDR

        + Responding

            - Incident response & management

        + Prediction

            - Risk & vulnerability sssessment
            - Attack surface analysis
            - Threat intelligence
    
    - Defense-in-Depth Layers

        + Policies, Procedures & Awareness
        + Physical
        + Perimeter
        + Internal network
        + Host
        + Application
        + DATA
    
    - What is risk ?

        + RISK = Threats X Vulnerabilities X Impact
        + RISK = Threats X Vulnerabilities X Asset Value
        + Level of RISK = Concequences X Likelihood

        + Levels of RISK - Extreme/Sever/High, Medium, Low

        + Risk matrix

            | Impact \ Likelihood   | Rare (1)  | Unlikely (2)  | Possible (3)  | Likely (4)    | Almost Certain (5)    |
            |-----------------------|----------:|--------------:|--------------:|--------------:|----------------------:|
            | Catastrophic (5)      | Low ⚪    | Medium 🟡     | High 🔴       | Critical 🔴   | Critical 🔴           |
            | Major (4)             | Low ⚪    | Medium 🟡     | High 🔴       | High 🔴       | Critical 🔴           |
            | Moderate (3)          | Low ⚪    | Medium 🟡     | Medium 🟡     | High 🔴       | High 🔴               |
            | Minor (2)             | Low ⚪    | Low ⚪        | Medium 🟡     | Medium 🟡     | High 🔴               |
            | Insignificant (1)     | Low ⚪    | Low ⚪        | Low ⚪        | Medium 🟡     | Medium 🟡             |
        
    - Risk management

        1. Phase 1 - Risk identification
        2. Phase 2 - Risk assessment
        3. Phase 3 - Risk treatment
        4. Phase 4 - Risk tracking
        5. Phase 5 - Risk review
    
    - Cyber threat intelligence

        + Strategic threat intelligence
        + Tactical threat intelligence
        + Operatinal threat intelligence
        + Technical threat intelligence
    
    - Threat intelligence lifecycle

        1. Planning & direction
        2. Collection
        3. Processing & exploitation
        4. Analysis & production
        5. Dissemination & integration
    
    - Threat modeling

        1. Identify security objectives
        2. Application overview

            - Identify roles
            - Identify key-usage scenario
            - Identify technologies
            - Identify application security mechanisms

        3. Decompose application

            - Identify trust boundries
            - Identify data flow
            - Identify entry points
            - Identify exit points

        4. Identify threat
        5. Identify vulnerabilities
    
    - Incident management

        + Incident management process

            1. Detect  
            2. Record  
            3. Classify  
            4. Triage  
            5. Notify  
            6. Contain  
            7. Investigate  
            8. Eradicate  
            9. Recover  
            10. Communicate  
            11. Close  
            12. Post-incident review  
            13. Remediate  
            14. Validate  
            15. Improve  
            16. Report & metrics  
            17. Retention & evidence  
            18. Review escalation & SLAs
        
        + Includes...

            - Vulnerability handling
            - Artifact handling
            - Announcement
            - Alerts
            - Incident handling
                
                + Triage
                + Reporting & detection
                + Incident response
                + Analysis
            
            - Other incident management services
        
        + Incident handling & response process

            1. Preparation
            2. Incident recording & assignment
            3. Incident triage
            4. Notification
            5. Containment
            6. Evidence gathering & forensic analysis
            7. Eradication
            8. Recovery
            9. Post-incident activities
                
                - Incident documentation
                - Incident impact assessment
                - Review & revise policies
                - Close the investigation
                - Incident disclosure
        
        + Role of Ai and ML in cybersecurity
        + How do Ai & ML prevent cyber attacks

6. Information security laws and standards

    - Payment Card Industry Data Security Standard (PCIDSS)

        + Build and maintain a secure network
        + Protect card holders data
        + Maintain vulnerability management program
        + Implement strong access control measures
        + Regularly monitor and test networks
        + Maintain an information security policy
    
    - ISO/IEC standards

        | Standard (year)                           | Key point (very short)                                                    |
        |-------------------------------------------|---------------------------------------------------------------------------|
        | ISO/IEC 15408 (2009)                      | Common Criteria — evaluation of IT product security (security assurance)  |
        | ISO/IEC 27000 (2018)                      | Overview and vocabulary for the ISMS family                               |
        | ISO/IEC 27001 (2022)                      | Requirements for establishing and certifying an ISMS                      |
        | ISO/IEC 27002 (2022)                      | Code of practice — security controls guidance                             |
        | ISO/IEC 27003 (2017)                      | Implementation guidance for an ISMS                                       |
        | ISO/IEC 27004 (2016)                      | Measurement, metrics and performance of ISMS                              |
        | ISO/IEC 27005 (2018)                      | Information security risk management guidance                             |
        | ISO/IEC 27011 (2008)                      | Telecom sector guidance for information security management               |
        | ISO/IEC 27017 (2015)                      | Cloud-specific security controls and shared-responsibility guidance       |
        | ISO/IEC 27018 (2014)                      | PII protection guidelines for public cloud processors                     |
        | ISO/IEC 27019 (2017)                      | Energy sector security controls (process control/SCADA context)           |
        | ISO/IEC 27031 (2011)                      | ICT readiness for business continuity — availability/resilience guidance  |
        | ISO/IEC 27033 (series; parts 2010–2015)   | Network security design, implementation and operation guidance            |
        | ISO/IEC 27034 (2011)                      | Application security — integrating security into SDLC                     |
        | ISO/IEC 27035 (2016)                      | Incident management — detection, response, lessons learned                |
        | ISO/IEC 27036 (series; 2013–2014)         | Supplier/vendor relationships and supply-chain security                   |
        | ISO/IEC 27701 (2019)                      | PIMS extension — privacy controls and requirements                        |
        | ISO/IEC 27799 (2016)                      | Health sector — information security guidelines for health informatics    |
        | ISO/IEC 29100 (2011)                      | Privacy framework — principals and high-level guidance                    |
        | ISO/IEC 29147 (2018)                      | Vulnerability disclosure — processes for reporting and handling vulns     |
        | ISO/IEC 30111 (2019)                      | Vulnerability handling and remediation processes                          |
        | ISO/IEC 20000-1 (2018)                    | IT service management system requirements (ITSM)                          |
    
    - Health insurance portability and accountability act (HIPAA)

        + Electronic transaction and code set standards
        + Privacy rule
        + Security rule
        + National identifier requirements
        + Enforcement rules
    
    - Sarbanes oxley acts (SOX)

        | Title                                                 | Key point (very short)                                                                        |
        |-------------------------------------------------------|-----------------------------------------------------------------------------------------------|
        | I — Public Company Accounting Oversight Board (PCAOB) | Creates PCAOB to oversee, inspect, and discipline public company auditors.                    |
        | II — Auditor Independence                             | Limits non‑audit services, requires audit partner rotation, strengthens auditor independence. |
        | III — Corporate Responsibility                        | CEO/CFO certification of reports and personal accountability for internal controls.           |
        | IV — Enhanced Financial Disclosures                   | Requires timely, transparent disclosures (off‑balance‑sheet, pro‑forma, material events).     |
        | V — Analyst Conflicts of Interest                     | Rules to manage and disclose analysts’ conflicts of interest.                                 |
        | VI — Commission Resources & Authority                 | Increases SEC authority, funding, and enforcement powers.                                     |
        | VII — Studies & Reports                               | Mandates GAO/SEC studies on accounting firm consolidation, credit agencies, enforcement, etc. |
        | VIII — Corporate & Criminal Fraud Accountability      | Criminal penalties for record tampering; whistleblower protections.                           |
        | IX — White‑Collar Crime Penalty Enhancements          | Harsher penalties and sentencing guidelines for financial and corporate crimes.               |
        | X — Corporate Tax Returns                             | Senate “sense” that CEOs should sign corporate tax returns (CEO accountability).              |
        | XI — Corporate Fraud & Accountability                 | Further fraud/obstruction offences, SEC freeze authority, stronger penalties and bans.        |
    
    - Digital millennium copyright act (DMCA)

        | Title / Section                                       | Key point (very short)                                                                                        |
        |-------------------------------------------------------|---------------------------------------------------------------------------------------------------------------|
        | Title I — 512 (Safe Harbors)                          | Limits ISP liability if notice-and-takedown, repeat-infringer policy, and designated agent requirements met.  |
        | 512(a)                                                | Transitory communications (mere conduit).                                                                     |
        | 512(b)                                                | Caching.                                                                                                      |
        | 512(c)                                                | Hosting/user‑uploaded content safe harbor with takedown.                                                      |
        | 512(d)                                                | Search engines/links safe harbor.                                                                             |
        | Title II — 1201 (Anti‑Circumvention)                  | Prohibits bypassing TPMs and trafficking in circumvention tools (with exemptions).                            |
        | Title III — 1202 (Copyright Management Info)          | Prohibits removal/alteration of CMI and false CMI.                                                            |
        | Title IV — Miscellaneous Provisions                   | Misc. rules (enforcement, interstate aspects, effective dates).                                               |
        | Title V — Protection of Copyright Management Systems  | Criminalizes tampering with access-control/CMI systems and strengthens penalties.                             |
        | Notice & Takedown                                     | Formal notice/counter‑notice procedures and repeat‑infringer termination.                                     |
        | Remedies                                              | Civil/statutory damages and criminal penalties for willful violations.                                        |

    - Federal information security management act (FISMA)

        | Area                          | Key point (very short)                                                        |
        |-------------------------------|-------------------------------------------------------------------------------|
        | Core requirement              | Federal agencies must implement agency-wide information security programs.    |
        | Risk-based controls           | Use risk management to select and apply security controls.                    |
        | NIST guidance                 | Follow NIST SP 800-series (RMF, controls, assessments).                       |
        | Continuous monitoring         | Ongoing monitoring, scanning, and reporting.                                  |
        | Authorization (A&A/RMF)       | Security authorization using Risk Management Framework.                       |
        | Incident reporting            | Mandatory incident handling and federal reporting.                            |
        | Annual reporting              | Agencies report security posture to OMB/Congress.                             |
        | Contractor/cloud oversight    | Ensure contractors/clouds meet federal security requirements.                 |
        | Independent assessment        | Regular audits/assessments (IG, auditors).                                    |
    
    - General data protection regulation (GDPR) principles

        + Lawfulness, fairness & transperancy
        + Purpose limitation
        + Data minimization
        + Accuracy
        + Storage limitation
        + Integrity & confidentiality
        + Accountability
    
    - Data protection act (DPA 2018)