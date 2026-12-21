# C1 03.53.45 only. Inputs in order: port3/status, port3/isr.
# Keep the stable dimensions separate from raw sync and require the complete reports.
function reject() { bad = 1; exit 1 }
{ bytes += length($0) + 1; if (bytes > 32768) reject() }
NR == FNR {
    if (FNR > 100) reject()
    if (/^Ver\[/) {
        if (++port != 1 || $1 != "Ver[20240527][0x162]" || $2 != "Port[3]") reject()
    }
    if ($0 == "[Stable Sync Info]") stable++
    if ($1 == "[14]") {
        if (stable != 1 || ++size != 1 || $2 !~ /^Sig:\[[0-9]+\]\([0-9]+\)x\[[0-9]+\]\([0-9]+\)@\[[-0-9]+\]Hz$/) reject()
        split($2, fields, /[][]/)
        width = fields[2]; height = fields[4]
    }
    if ($1 == "[PHY" && $2 == "Info]=>") {
        if (++phy != 1 || $3 != "PHY" || $4 !~ /^Lock\[[01]\]$/) reject()
        lock = substr($4, 6, 1)
    }
    if ($1 == "[57]" && $2 ~ /^LowPowerTimeStamp/) last = FNR
    lines = FNR
    next
}
{
    if (FNR > 177 || $1 != "Port" || $2 != "[3]" || $5 != sprintf("TYPE[%02d]", FNR-1)) reject()
    if (FNR == 36 || FNR == 37 || FNR == 62 || FNR == 83 || FNR == 110) {
        if ($8 !~ /^\[[0-9]+\]$/ || NF != 8) reject()
        names = names $6
        counters = counters " " substr($8, 2, length($8)-2)
    }
}
END {
    if (bad || port != 1 || size != 1 || phy != 1 || stable != 1 || lines != last || FNR != 177 ||
        names != "[VMON_VMEAS_IRQ][VMON_HMEAS_IRQ][DEFRAMER_VSYNC_IRQ][PKTDEC_AVIIF_CHG_IRQ][PKTDEC_AVIIF_RCV_IRQ]") exit 1
    print 3, width, height, lock counters
}
