// Fills the reserved block of an ESP32 app image and fixes checksum + SHA-256
const MARKER = 'BRAINPLUGCFG:v1\0';
const FIELDS = { ssid: [16, 32], wifi: [49, 64], web: [114, 64], ble: [179, 64] };

function checksumInfo(b) {
  if (b[0] !== 0xE9) throw new Error('Not an ESP32 app image');
  const view = new DataView(b.buffer, b.byteOffset, b.byteLength);
  let off = 24, sum = 0xEF;
  for (let i = 0; i < b[1]; i++) {
    const len = view.getUint32(off + 4, true);
    off += 8;
    if (off + len > b.length) throw new Error('Firmware file is truncated');
    for (let j = off; j < off + len; j++) sum ^= b[j];
    off += len;
  }
  return { pos: off + 15 - (off % 16), sum };
}

async function patchFirmware(source, values) {
  const b = new Uint8Array(source).slice();
  const marker = new TextEncoder().encode(MARKER);
  const hits = [];
  for (let i = b.indexOf(marker[0]); i >= 0; i = b.indexOf(marker[0], i + 1)) {
    if (marker.every((c, k) => b[i + k] === c)) hits.push(i);
  }
  if (hits.length !== 1) throw new Error('Config block not found in firmware');
  if (checksumInfo(b).sum !== b[checksumInfo(b).pos]) throw new Error('Firmware checksum is wrong');

  for (const [name, [offset, max]] of Object.entries(FIELDS)) {
    const data = new TextEncoder().encode(values[name] || '');
    if (data.length > max) throw new Error(`${name}: max. ${max} bytes`);
    const at = hits[0] + offset;
    b.fill(0, at, at + max + 1);
    b.set(data, at);
  }

  const { pos, sum } = checksumInfo(b);
  b[pos] = sum;
  if (b[23] === 1) {
    const hash = await crypto.subtle.digest('SHA-256', b.subarray(0, pos + 1));
    b.set(new Uint8Array(hash), pos + 1);
  }
  return b;
}
if (typeof module !== 'undefined') module.exports = { patchFirmware };
