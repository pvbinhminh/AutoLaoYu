# AutoLaoYu

A Windows automation tool for managing proxy entries in LaoYu through Windows UI automation, with TCP socket and HTTP API interfaces.

## Overview

AutoLaoYu provides a programmatic interface for automating repetitive proxy-management operations in the LaoYu application.

It runs two server interfaces concurrently and communicates with the target application through Windows API controls.

## Features

- **Proxies Import** — Add multiple proxy entries at once.
- **Delete All** — Remove all proxy entries.
- **Remove Unavailable Entries** — Select and delete unavailable proxies.
- **Refresh** — Trigger proxy validation.
- **TCP Interface** — Accept JSON requests over a TCP socket.
- **HTTP API** — Expose the same operations through HTTP endpoints.
- **JSON Responses** — Return operation status and messages.

## Architecture

AutoLaoYu consists of three main components:

- **Server:** Hosts the TCP socket server and HTTP API server.
- **ToolChina:** Handles interactions with the LaoYu application using Windows API.
- **WinAPIHelpers:** Provides helper functions for locating and interacting with Windows controls.

Both server interfaces run concurrently on separate threads.

! This project uses some external libraries, such as nlohmann; please do not get confused.

## API Reference

Default ports:

| Interface | Port |
|---|---:|
| TCP Socket | `8888` |
| HTTP API | `9999` |

### HTTP Endpoints

| Method | Endpoint | Description |
|---|---|---|
| `POST` | `/api/add_list_proxy` | Add a list of proxy entries |
| `GET` | `/api/delete_all_proxy` | Delete all proxy entries |
| `DELETE` | `/api/delete_err_proxy_count` | Remove unavailable entries |
| `GET` | `/api/refresh_proxy` | Trigger proxy validation |

### Example Requests

**Add proxy entries**

```bash
curl -X POST http://127.0.0.1:9999/api/add_list_proxy \
  -H "Content-Type: application/json" \
  -d '["ip:port:user:pass", "ip:port:user:pass"]'
```

**Delete all entries**

```bash
curl http://127.0.0.1:9999/api/delete_all_proxy
```

**Remove unavailable entries**

```bash
curl -X DELETE http://127.0.0.1:9999/api/delete_err_proxy_count
```

**Refresh**

```bash
curl http://127.0.0.1:9999/api/refresh_proxy
```

### Response Format

All API operations return JSON responses using the following structure:

```json
{
  "code": 1,
  "msg": "Operation completed successfully"
}
```

- `code`: `1` indicates success; `0` indicates failure.
- `msg`: A message describing the result.

### TCP Socket Protocol

The TCP interface accepts JSON requests using this structure:

```json
{
  "route": "api/add_list_proxy",
  "param": [
    "ip:port:user:pass"
  ]
}
```

Supported routes:

- `api/add_list_proxy`
- `api/delete_all_proxy`
- `api/delete_err_proxy_count`
- `api/refresh_proxy`

## Requirements

- Windows
- Visual Studio 2022 or compatible MSVC toolset (`v143`)
- Windows SDK 10.0
- C++17 compiler support

## Build

1. Clone the repository:

   ```bash
   git clone https://github.com/pvbinhminh/AutoLaoYu.git
   ```

2. Open `AutoLaoYu.sln` in Visual Studio.
3. Select `Release | x64`.
4. Build the solution.

## Usage

1. Start the LaoYu application.
2. Ensure its main window is available.
3. Run the compiled `AutoLaoYu.exe`.
4. Send requests through the TCP socket or HTTP API.

The automation depends on the target application's window structure and control labels. Changes to the LaoYu UI may require corresponding updates to the automation code.

## Security Notes

- The current server implementation binds to `INADDR_ANY`, meaning it listens on all available network interfaces.
- The API does not implement authentication.
- Do not expose these endpoints to untrusted networks.
- Operations such as deleting all entries modify the target application's state.

## Project Status

Work in progress.

## License

This project is licensed under the GNU General Public License v3.0.
See [LICENSE](LICENSE) for details.
