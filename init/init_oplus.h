/*
 * Copyright (C) 2023 The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 */

#pragma once

#include <cstddef>

constexpr const char* RO_PROP_SOURCES[] = {
        nullptr, "product.", "product_services.", "odm.", "vendor.",
        "vendor_dlkm.", "system.", "system_ext.", "bootimage.",
};

struct OplusVariant {
    const char* model;
    const char* device;
    const char* marketname;
    const char* fingerprint;
};

// Index 0..3 correspond to ro.boot.hw_region_id 1..4 on prjname 21842; index 4 is CN 21841.
constexpr OplusVariant OVALTINE_VARIANTS[] = {
        // 0: IN (region 1)
        {
                "CPH2413",
                "OP5552L1",
                "OnePlus 10T 5G",
                "OnePlus/CPH2413/OP5552L1:13/SKQ1.221119.001/S.123ec2a_6b801_6ff30:user/release-keys",
        },
        // 1: EU / Global (region 2)
        {
                "CPH2415",
                "OP5552L1",
                "OnePlus 10T 5G",
                "OnePlus/CPH2415/OP5552L1:15/AP3A.240617.008/S.2122e42-d896-1:user/release-keys",
        },
        // 2: NA (region 3)
        {
                "CPH2417",
                "OP5552L1",
                "OnePlus 10T 5G",
                "OnePlus/CPH2417/OP5552L1:15/AP3A.240617.008/S.1dff9a8_1cc71-144ca:user/release-keys",
        },
        // 3: TMO (region 4)
        {
                "CPH2419",
                "OP5552L1",
                "OnePlus 10T 5G",
                "OnePlus/CPH2419/OP5552L1:13/SKQ1.221119.001/S.123ec2a_6b801_6ff30:user/release-keys",
        },
        // 4: CN (prjname 21841)
        {
                "PGP110",
                "OP5551L1",
                "OnePlus Ace Pro",
                "OnePlus/PGP110/OP5551L1:14/UP1A.230620.001/S.1317e36_a82b-2:user/release-keys",
        },
};
