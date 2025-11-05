# Simple Port Scanner

A lightweight TCP port scanner written in C that efficiently identifies open ports on a target system.

## Features

- Fast sequential port scanning (1-1000 by default)
- Configurable connection timeouts
- Progress indicator during scanning
- Clean and simple output format
- IPv4 support
- Lightweight and dependency-free

## Building

```sh
gcc -Wall -o scanner portscanner.c
```

## Usage

### Basic Usage
```sh
./scanner <ip_address>
```

### Examples

Scan a local system:
```sh
./scanner 127.0.0.1
```

Scan a remote host:
```sh
./scanner 192.168.1.1
```

## Technical Details

The scanner works by:
1. Attempting TCP connections to each port
2. Using timeout settings to handle filtered ports
3. Reporting successfully connected ports as open
4. Showing progress every 50 ports

## Security Notice

⚠️ Only use this tool on systems you own or have explicit permission to scan. Unauthorized port scanning may be illegal in your jurisdiction.

## Limitations

- Single-threaded sequential scanning
- IPv4 only
- Fixed timeout values
- Basic output format
- May not detect all open ports due to:

    - Firewalls dropping/filtering packets (no response vs explicit rejection)
    - Services bound only to localhost (127.0.0.1) when scanning external IPs
    - Different connection timeout behaviors across systems
    - UDP ports not supported (TCP only)

## Future Improvements
 
- [ ] Multi-threading support for faster scanning
- [ ] Configurable port ranges
- [ ] Custom timeout settings
- [ ] Service detection
- [ ] IPv6 support
- [ ] JSON/CSV output formats
- [ ] Stealth scan techniques (SYN scan)
- [ ] UDP port scanning support
- [ ] Non-blocking sockets with select/poll for efficiency

## License

This is free software. Use at your own risk.



