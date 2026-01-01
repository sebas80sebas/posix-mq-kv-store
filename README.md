# POSIX Message Queue Key-Value Store

## Project Description
A simple client-server key-value store implemented in C using POSIX message queues for inter-process communication (IPC). This project serves as an educational example of building a distributed system with basic IPC mechanisms.

## Original Project Description (Spanish)
For the original requirements and detailed description of the project in Spanish, please refer to:
[project_description_es.pdf](project_description_es.pdf)


## Features
The key-value store supports the following operations:
*   `destroy()`: Initializes the service, destroying all previously stored key-value pairs.
*   `set_value(key, value1, N_value2, V_value2, value3)`: Inserts a new key-value pair. `value1` is a string, `V_value2` is a vector of doubles with `N_value2` dimensions, and `value3` is a `Coord` struct (`x, y`).
*   `get_value(key, value1, N_value2, V_value2, value3)`: Retrieves the values associated with a given key.
*   `modify_value(key, value1, N_value2, V_value2, value3)`: Modifies the values for an existing key.
*   `delete_key(key)`: Deletes a specific key-value pair.
*   `exist(key)`: Checks if a key exists in the store.

## Architecture
The system follows a client-server architecture:
*   **`server-mq`**: The central server process. It listens for client requests on a designated POSIX message queue (`/server_queue`). It handles key-value operations and responds to clients. The server is multi-threaded to concurrently process requests.
*   **`libclaves.so` (Shared Library)**: Acts as a proxy for client applications. It exposes a simple API (`kv-store.h`) that abstracts away the complexities of message queue communication. Client applications link against this library.
*   **`client-app`**: A sample client application that demonstrates how to use `libclaves.so` to interact with the key-value store.
*   **`kv-store.c`**: Contains the core logic for managing the key-value data, including file-based storage for persistence (within the `Storage/` directory).
*   **`Storage/` Directory**: Used for persistent storage of key-value pairs, where each key corresponds to a file containing its associated values.

## Building the Project

To compile all components (server, shared library, and client application), navigate to the project root directory and run:

```bash
make
```

To clean up compiled binaries and object files:

```bash
make clean
```

## How to Run

1.  **Start the server:**
    Open a terminal and execute the server binary:
    ```bash
    ./server-mq
    ```

2.  **Run the client:**
    Open a *separate* terminal and run the client application. It's crucial to set the `LD_LIBRARY_PATH` environment variable so the system can locate the `libclaves.so` shared library.

    ```bash
    LD_LIBRARY_PATH=. ./client-app
    ```

## File Structure

```
.
├── client-app/           # Client application source and executable
├── server-mq/            # Server application source and executable
├── kv-store.h            # Header for key-value store API
├── kv-store.c            # Key-value store implementation (file-based persistence)
├── proxy-library.c       # Implementation of the shared library (message queue client)
├── libclaves.so          # Compiled shared library
├── Makefile              # Build script
├── comandos.txt          # Original commands (can be removed)
└── Storage/              # Directory for persistent key-value data
    └── 1                 # Example key-value file
```

