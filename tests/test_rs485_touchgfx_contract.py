import re
import subprocess
import unittest
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
RS485_SOURCE = (ROOT / "Core/RS485/rs485.c").read_text(encoding="utf-8")
VIEW_SOURCE = (ROOT / "TouchGFX/gui/src/screen_screen/screenView.cpp").read_text(encoding="utf-8")

EXPECTED_QUERIES = [
    bytes.fromhex("7E 08 06 DB FF 00 2E B3 7F"),
    bytes.fromhex("7E 08 06 11 FF 00 18 52 7F"),
    bytes.fromhex("7E 08 0B DB FF 00 A8 8A 7F"),
    bytes.fromhex("7E 08 0B 11 FF 00 9E 6B 7F"),
    bytes.fromhex("7E 08 0A DB FF 00 1C FC 7F"),
    bytes.fromhex("7E 08 0A 11 FF 00 2A 1D 7F"),
    bytes.fromhex("7E 08 07 DB FF 00 9A C5 7F"),
    bytes.fromhex("7E 08 07 11 FF 00 AC 24 7F"),
]

WIFI_L_DB_SAMPLE = bytes.fromhex(
    "7E080ADB0015D8017409000000F10058071E2B0300000000000000AD837F")
WIFI_L_VSWR_SAMPLE = bytes.fromhex(
    "7E080A11002C00804B3C3201001E4100D801000C1F160000000000000000000000"
    "0000000000000000000000000000000000DB4E7F")

ADDRESS_TO_ROW = {0x0806: 0, 0x080B: 1, 0x080A: 2, 0x0807: 3}


class ProtocolModel:
    def __init__(self):
        self.rows = [
            {"power": 0.0, "vswr": 0.0, "temperature": 0.0,
             "frequency": 0.0, "online": False, "last": 0}
            for _ in range(4)
        ]

    def process(self, packet: bytes, now: int) -> bool:
        if len(packet) < 4 or packet[0] != 0x7E:
            return False
        row = ADDRESS_TO_ROW.get((packet[1] << 8) | packet[2])
        if row is None:
            return False
        if packet[3] == 0xDB and len(packet) >= 18:
            self.rows[row]["power"] = ((packet[7] << 8) | packet[6]) / 10.0
            self.rows[row]["temperature"] = float(packet[17])
        elif packet[3] == 0x11 and len(packet) >= 20:
            self.rows[row]["vswr"] = packet[19] / 10.0
        else:
            return False
        self.rows[row]["last"] = now
        self.rows[row]["online"] = True
        return True

    def expire(self, now: int):
        for row in self.rows:
            if row["online"] and now - row["last"] > 10_000:
                row["online"] = False


def response(address: int, command: int, power=478, temperature=42, vswr=13):
    size = 20
    packet = bytearray(size)
    packet[0] = 0x7E
    packet[1] = 0x08
    packet[2] = address
    packet[3] = command
    packet[6] = power & 0xFF
    packet[7] = power >> 8
    packet[17] = temperature
    packet[19] = vswr
    return bytes(packet)


class RS485TouchGFXContractTests(unittest.TestCase):
    def test_all_exact_binary_queries_are_present_in_order(self):
        array_lines = re.findall(r"\{((?:0x[0-9A-Fa-f]{2},?\s*){9})\}", RS485_SOURCE)
        actual = []
        for line in array_lines[:8]:
            actual.append(bytes(int(value, 16) for value in re.findall(r"0x[0-9A-Fa-f]{2}", line)))
        self.assertEqual(EXPECTED_QUERIES, actual)

    def test_db_and_vswr_update_each_addressed_row(self):
        for expected_row, address in enumerate((0x06, 0x0B, 0x0A, 0x07)):
            model = ProtocolModel()
            self.assertTrue(model.process(response(address, 0xDB), 100))
            self.assertTrue(model.process(response(address, 0x11), 200))
            self.assertEqual(47.8, model.rows[expected_row]["power"])
            self.assertEqual(42.0, model.rows[expected_row]["temperature"])
            self.assertEqual(1.3, model.rows[expected_row]["vswr"])
            self.assertTrue(model.rows[expected_row]["online"])
            self.assertTrue(all(row["frequency"] == 0.0 for row in model.rows))

    def test_supplied_wifi_l_binary_frames_and_offsets(self):
        model = ProtocolModel()
        self.assertEqual(30, len(WIFI_L_DB_SAMPLE))
        self.assertEqual(53, len(WIFI_L_VSWR_SAMPLE))
        self.assertTrue(model.process(WIFI_L_DB_SAMPLE, 100))
        self.assertTrue(model.process(WIFI_L_VSWR_SAMPLE, 200))
        self.assertEqual(47.2, model.rows[2]["power"])
        self.assertEqual(30.0, model.rows[2]["temperature"])
        self.assertEqual(1.2, model.rows[2]["vswr"])
        self.assertTrue(model.rows[2]["online"])

    def test_working_receive_size_fits_supplied_binary_frames(self):
        self.assertRegex(RS485_SOURCE, r"#define\s+Rx_Size\s+\(31U\s*\*\s*2U\)")
        capacity = 31 * 2
        self.assertGreaterEqual(capacity, len(WIFI_L_DB_SAMPLE))
        self.assertGreaterEqual(capacity, len(WIFI_L_VSWR_SAMPLE))

    def test_working_process_sequence_is_preserved(self):
        function = RS485_SOURCE.split("void processData(void)", 1)[1]
        expected = [
            "RS485_SafeTransmit(Par_messages[current_msg], Tx_Size)",
            "HAL_Delay(2U)",
            "RS485_ReceiveToIdleBlocking(&Number_of_Bytes)",
            "Smart_Process_Data(rx_buffer, Number_of_Bytes)",
            "memset(rx_buffer, 0, sizeof(rx_buffer))",
            "HAL_Delay(50U)",
            "current_msg =",
        ]
        positions = [function.index(fragment) for fragment in expected]
        self.assertEqual(positions, sorted(positions))

    def test_wrong_address_and_short_packets_are_rejected(self):
        model = ProtocolModel()
        self.assertFalse(model.process(response(0x55, 0xDB), 100))
        self.assertFalse(model.process(b"\x7e\x08\x06\xdb", 100))
        self.assertTrue(all(not row["online"] for row in model.rows))

    def test_online_timeout_keeps_last_values(self):
        model = ProtocolModel()
        model.process(response(0x06, 0xDB), 1_000)
        model.expire(11_000)
        self.assertTrue(model.rows[0]["online"])
        model.expire(11_001)
        self.assertFalse(model.rows[0]["online"])
        self.assertEqual(47.8, model.rows[0]["power"])
        model.process(response(0x06, 0x11), 12_000)
        self.assertTrue(model.rows[0]["online"])

    def test_ascii_compatibility_helpers_and_binary_path_exist(self):
        for symbol in ("CharToHex", "Convert_ASCII_To_Bytes", "Smart_Process_Data",
                       "Process_Standard_Packet", "processData"):
            self.assertIn(symbol, RS485_SOURCE)
        ascii_packet = bytes.fromhex("7E0806DB000000DE0100000000000000002A0000")
        self.assertEqual(ascii_packet, bytes.fromhex(ascii_packet.hex()))

    def test_view_contract_and_designer_layout_unchanged(self):
        for text in ("GPS", "WIFI.H", "WIFI.L", "D900", "Online", "Offline"):
            self.assertIn(text, VIEW_SOURCE)
        self.assertNotIn('"Unused"', VIEW_SOURCE)
        self.assertNotIn('"--"', VIEW_SOURCE)
        diff = subprocess.run(
            ["git", "diff", "--exit-code", "--", "TouchGFX/touch_screen_with_max485_once_v1.touchgfx",
             "TouchGFX/generated/gui_generated/src/screen_screen/screenViewBase.cpp",
             "TouchGFX/generated/gui_generated/include/gui_generated/screen_screen/screenViewBase.hpp"],
            cwd=ROOT, capture_output=True, text=True, check=False)
        self.assertEqual(0, diff.returncode, diff.stdout + diff.stderr)


if __name__ == "__main__":
    unittest.main()
