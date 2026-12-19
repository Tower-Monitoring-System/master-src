#ifndef GOOGLE_SHEET_CONFIG_H
#define GOOGLE_SHEET_CONFIG_H

#include "GoogleSheetUploader.h"

namespace GoogleSheetConfig {

// SCRIPT_URL and SHARED_SECRET must match the deployed Apps Script Web App.
constexpr char SCRIPT_URL[] =
    "https://script.google.com/macros/s/AKfycbyjs1nUwfbzD2DOXQffsZXdvsQ1tN7uQ6UO06_q2PvBU_-E_iz8VWRyMiCSQfW7TXDC/exec";
constexpr char SHARED_SECRET[] = "ph5CC7YKt8QIZelCsIcAg5TGovQtTtjR/QHboHMF1Os=";
constexpr char TOWER_ID[] = "TWR-01";
constexpr uint16_t NODE_ID = 1U;

// For certificate verification, provide the trusted CA and disable ALLOW_INSECURE_TLS.
constexpr char ROOT_CERTIFICATE[] = "";
constexpr bool ALLOW_INSECURE_TLS = true;

// Separate deadlines bound DNS/TCP/TLS setup and each complete header or payload write.
constexpr uint32_t CONNECT_TIMEOUT_MS = 5000UL;
constexpr uint32_t WRITE_TIMEOUT_MS = 8000UL;
constexpr uint32_t INITIAL_RETRY_MS = 5000UL;
constexpr uint32_t MAXIMUM_RETRY_MS = 300000UL;

static const GoogleSheetUploaderConfig UPLOADER = {
    SCRIPT_URL,
    SHARED_SECRET,
    TOWER_ID,
    NODE_ID,
    ROOT_CERTIFICATE,
    ALLOW_INSECURE_TLS,
    CONNECT_TIMEOUT_MS,
    WRITE_TIMEOUT_MS,
    INITIAL_RETRY_MS,
    MAXIMUM_RETRY_MS,
};

}  // namespace GoogleSheetConfig

#endif
