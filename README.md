# Tower Master

ESP32 gateway for LoRa v1 telemetry and Google Apps Script uploads.

**UART framing → packet validation → duplicate detection → NVS queue → asynchronous HTTPS**

| Stage | Algorithm and limits |
|---|---|
| LoRa framing | Fixed 23-byte data and 13-byte ACK frames with CRC-16/CCITT. The streaming parser resynchronizes on the two-byte magic and consumes at most 64 UART bytes per loop. |
| Admission | The receiver validates Node ID and flags, and remembers eight recent identities. A full queue or storage failure leaves the pending packet unacknowledged so the Node can retry. Duplicate packets receive an ACK without another insert. |
| Persistence | CRC-checked NVS slots hold up to 32 FIFO records. The Master persists accepted telemetry before ACK. It also ACKs and discards records that fail the upload contract to end futile retries. |
| Time | UTC+7 timestamps follow NTP synchronization. Same-boot recovery estimates capture time from uptime for intervals up to seven days. Other unsynchronized records use the current synchronized time. |
| Upload | A dedicated task sends one record when one or two are queued, or a batch of three to 32. Failed writes use exponential backoff from 5 s to 300 s. Queue generation guards against deleting a new record after a concurrent clear. |
| Wi-Fi | The provisioning state machine keeps LoRa receive active. Candidate credentials replace the saved profile after successful connection. |

## Data contract and verification

X is absolute roll, Y is legacy pitch, and Z is absolute spatial tilt. Uploads require X/Y/Z and battery voltage. Temperature is optional. The upload task dequeues after a complete TLS request write, so firmware cannot confirm that Sheets accepted the data.

The companion Node integration exercises LoRa framing and sender behavior with a simulated Master ACK. Master throughput, NVS durability under power loss, and RF latency have no recorded measurements in this repository. [Node verification scope](https://github.com/Tower-Monitoring-System/node-src/blob/main/tests/BENCHMARK_REPORT.md)
