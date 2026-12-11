#
# This file is part of the AmiGUS CAMD MIDI driver.
#
# AmiGUS CAMD MIDI driver is free software: you can redistribute it and/or modify
# it under the terms of the GNU Lesser General Public License as published by
# the Free Software Foundation, version 3 of the License only.
#
# AmiGUS CAMD MIDI driver is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
# See the GNU Lesser General Public License for more details.
#
# You should have received a copy of the GNU Lesser General Public License
# along with AmiGUS CAMD MIDI driver.
#
# If not, see <http://www.gnu.org/licenses/>.
#

import csv
import re

# 1. Define file paths
input_log_file = "AmiGUS-CAMDz2.log"
output_csv_file = "AmiGUS-CAMDz2.csv"

# 2. Tick rate constants (24,576,000 ticks/sec * 60 sec = 1,474,560,000 ticks/min)
TICKS_PER_SECOND = 24576000
TICKS_PER_MINUTE = TICKS_PER_SECOND * 60

# 3. Map short parameter keys to full CSV column names
PARAM_MAP = {
    "ch": "channel",
    "no": "note",
    "ve": "velocity",
    "ba": "bank",
    "pr": "preset",
    "vc": "voice",
    "fl": "flags",
    "so": "startOffset",
    "eo": "endOffset",
    "lo": "loopOffset",
    "rt": "rate",
    "vL": "volumeLeft",
    "vR": "volumeRight",
    "At": "Attack",
    "De": "Decay",
    "Su": "Sustain",
    "Re": "Release",
    "vo": "volume",
    "via": "Via",
}

# 4. CSV column headers
headers = ["level", "timestamp", "action"] + list(PARAM_MAP.values()) + ["unparsed"]

# 5. Regex patterns
line_pattern = re.compile(
    r"^(?P<level>[A-Za-z]):\s+"
    r"@min\s+(?P<minute>\d+)-0x(?P<hex_ticks>[0-9a-fA-F]+)\s+"
    r"(?P<action>\S+)"
    r"(?:\s+(?P<params>.*))?$"
)

# Matches key-value pairs plus optional trailing comma/whitespace
param_pattern = re.compile(r"\b([A-Za-z]{2,3})\s+([0-9A-Fa-fxX]+)\b,?")


def convert_log_to_csv(log_path, csv_path):
    with open(log_path, "r", encoding="utf-8") as infile, \
         open(csv_path, "w", newline="", encoding="utf-8") as outfile:
        
        writer = csv.DictWriter(outfile, fieldnames=headers)
        writer.writeheader()
        
        for line in infile:
            line = line.strip()
            if not line:
                continue
                
            match = line_pattern.match(line)
            if match:
                data = match.groupdict()
                
                # Calculate timestamp
                minute = int(data["minute"])
                remaining_ticks = int(data["hex_ticks"], 16)
                elapsed_seconds = (TICKS_PER_MINUTE - remaining_ticks) / TICKS_PER_SECOND
                
                if round(elapsed_seconds, 6) >= 60.0:
                    minute += 1
                    elapsed_seconds = 0.0
                
                timestamp = f"{minute:02d}:{elapsed_seconds:09.6f}"
                
                # Build row dictionary
                row = {
                    "level": data["level"],
                    "timestamp": timestamp,
                    "action": data["action"],
                }
                
                # Extract known parameters and track leftover segments
                params_str = data["params"] or ""
                leftover_parts = []
                last_idx = 0
                
                for p_match in param_pattern.finditer(params_str):
                    key, val = p_match.group(1), p_match.group(2)
                    if key in PARAM_MAP:
                        # Capture any unparsed text appearing before this valid parameter
                        gap = params_str[last_idx:p_match.start()].strip(" ,")
                        if gap:
                            leftover_parts.append(gap)
                        row[PARAM_MAP[key]] = val
                        last_idx = p_match.end()
                
                # Capture any remaining text after the last recognized parameter
                trailing = params_str[last_idx:].strip(" ,")
                if trailing:
                    leftover_parts.append(trailing)
                    
                if leftover_parts:
                    row["unparsed"] = " ".join(leftover_parts)
                        
                writer.writerow(row)
            else:
                writer.writerow({
                    "level": "UNPARSED",
                    "unparsed": line
                })


if __name__ == "__main__":
    convert_log_to_csv(input_log_file, output_csv_file)
    print(f"Conversion complete. Saved to {output_csv_file}")
