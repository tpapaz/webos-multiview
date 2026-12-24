# C1 03.53.45. One sample, port3/isr then port0/isr. No raw report output.
function reject() { bad = 1; exit 1 }
BEGIN {
    if (ARGC != 3) reject()
    label[11] = "[TMDSQPCLK_OFF_CHG_IRQ]"
    label[29] = "[TMDSVALID_STABLE_CHG_IRQ]"
    label[110] = "[PKTDEC_AVIIF_RCV_IRQ]"
}
FNR == 1 {
    if (++sample > 2 || (sample == 2 && rows != 177)) reject()
    port = sample == 1 ? "[3]" : "[0]"
}
{
    rows = FNR
    bytes += length($0) + 1
    if (bytes > 32768 || rows > 177 || $1 != "Port" || $2 != port ||
        $3 != ":" || $4 != "ISR" || $5 != sprintf("TYPE[%02d]", rows - 1)) reject()
    if (rows in label) {
        if (NF != 8 || $6 != label[rows] || $7 != "=" || $8 !~ /^\[[0-9]+\]$/) reject()
        value = substr($8, 2, length($8) - 2)
        if (length(value) > 10 || value + 0 > 2147483647) reject()
        count[sample,rows] = value
    }
}
END {
    if (bad || sample != 2 || rows != 177) exit 1
    # Each pair is HDMI 1 then HDMI 4. AVI, clock-off changes, stable-valid changes.
    line = count[1,110] " " count[2,110] " " count[1,11] " " count[2,11] " " count[1,29] " " count[2,29]
    if (length(line) >= 64) exit 1
    print line
}
