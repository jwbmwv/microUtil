# API and validation contract

| Function | Contract | Tests |
|---|---|---|
| `ceil_div(value, divisor)` | Unsigned ceiling quotient. Requires a nonzero divisor. | Exhaustive 8-bit and 64-bit limit |
| `next_index(index, capacity)` | Next circular position. Requires index less than capacity. | Exhaustive 8-bit including capacity one |
| `range_fits(first, count)` | Nonempty range whose last index fits the unsigned type. | Exhaustive 8-bit and 64-bit limit |
| `sign(value)` | Returns −1, 0 or 1 in the input type. Both zeros and unordered values yield zero. | Signed minimum, unsigned, negative zero and NaN |
| `to_underlying(E)` | Returns underlying enum value, constexpr | Enum compile-time |
| `forward_like<Like>(x)` | Propagates const and reference category | Const, volatile and reference cases |
| `byteswap(T)` | Reverses bytes of integral T | 32-bit constexpr |
| `bit_reverse(T)` | Reverses all value bits | 8-bit constexpr |
| `bit_compress(x,m)` | Packs bits selected by mask to LSB | Exhaustive 8-bit round trip |
| `bit_expand(x,m)` | Deposits low bits into selected positions | Exhaustive 8-bit round trip |
| `bit_repeat(x,n)` | Repeats n low bits across width, returning zero for n outside [1, digits] | 8-bit constexpr |
| `shl`, `shr` | Unsigned values only. Negative counts reverse direction. Magnitudes at least the width yield zero | Edge constexpr |
| `add_sat`, `sub_sat`, `mul_sat`, `div_sat` | Saturating arithmetic; div requires nonzero divisor | Boundary constexpr |
| `checked_add/sub/mul` | True if overflow; output unchanged on overflow | Exhaustive signed and unsigned 8-bit results and failure preservation |

### Upstream API ownership

`etl::expected`, `etl::ranges`, `etl::span`, `etl::inplace_function` and fixed-capacity containers are defined and maintained by ETL. `microutil::embedded_expected` is only a stable spelling of ETL's type, not a standard `expected` substitute. `microutil::md` exposes the chosen native or Kokkos types; these may differ across toolchains.

### Known gaps

C++29 signed shifts and final standard signatures; C++26 exact `std::ckd_*` semantics; comprehensive tests for all integer widths; backend build/ABI matrix; Kokkos native-vs-backport operator compatibility; ETL profile integration tests. Treat these as open issues rather than silently claiming conformance.

### Library version

Edit the three component macros in `include/microutil/version.hpp` to release a new version.
CMake reads these for `PROJECT_VERSION`. The header and `<microutil/util.hpp>` expose
`microutil::version()`, a constexpr noexcept function returning a `version_info`
with unsigned 16-bit `major`, `minor` and `patch` fields.
`number()` encodes major × 10000 + minor × 100 + patch. Keep minor and patch
below 100 for unique encodings. The static `string()` returns the library's
dotted version literal, independent of the instance.
Preprocessor equivalents are `MICROUTIL_VERSION_MAJOR`, `MICROUTIL_VERSION_MINOR`,
`MICROUTIL_VERSION_PATCH`, `MICROUTIL_VERSION_NUMBER` and `MICROUTIL_VERSION_STRING`.

### Scalar and count helpers

Include `<microutil/numeric.hpp>` or `<microutil/util.hpp>`. All four functions are constexpr and
noexcept. The two-argument functions require the same unsigned integral type
for both operands. Scalar sign accepts integral and floating-point types.
All exclude bool. A successful range check guarantees the inclusive last
index fits. The one-past-end index may still overflow.

## Embedded primitives

All operations below are constexpr and noexcept. Use `<microutil/util.hpp>` or the
individual header. Checked operations return true on failure and leave the
output unchanged. For success they write the result and return false.
Count arguments use matching unsigned integral types other than bool.

### Bit fields

`<microutil/bit_field.hpp>` acts on the same unsigned value types as `<microutil/bit.hpp>`.
Positions start at zero in the least significant bit. These are value
operations. The caller controls volatile register access.

| API | Contract |
|---|---|
| `bit_mask<T>(position)` | One selected bit, or zero outside the type. |
| `low_mask<T>(width)` | Low bits selected up to the type width. Zero selects none. |
| `field_mask<T>(offset,width)`, `field_extract(value,offset,width)` | A contiguous mask or its right-aligned value. Empty or out-of-bounds fields yield zero. |
| `field_insert(value,field,offset,width)` | Replaces only selected bits, truncating the field. Empty or invalid fields leave the value unchanged. |
| `field_fits(value,width)` | True when all significant bits fit. Zero fits a zero-width field. |
| `sign_extend<T>(value,width)` | Decode low two's-complement bits of an unsigned value into a signed result. Zero width or width exceeding either type returns zero. |
| `has_all_bits`, `has_any_bits`, `has_no_bits` | Test masked bits. For an empty mask the answers are true, false and true respectively. |

### Storage and address ranges

| Header and API | Contract |
|---|---|
| `microutil/alignment.hpp` — `is_aligned`, `align_down`, `alignment_padding` | Arbitrary positive alignments. Padding is zero when aligned. The predicate rejects zero alignment. |
| `microutil/alignment.hpp` — `checked_align_up(value,alignment,out)` | Rejects zero alignment and unrepresentable rounded results. |
| `microutil/alignment.hpp` — `checked_size_bytes<T>(count,out)` | Checks the product of a size_t count and sizeof(T). |
| `microutil/range.hpp` — `range_within(offset,length,capacity)` | Checks buffer containment. Empty ranges at capacity are valid. |
| `microutil/range.hpp` — `ranges_overlap(first,count,other,other_count)` | Checks linear index ranges without computing exclusive endpoints. Empty or wrapping ranges return false. Validate untrusted ranges separately with `range_fits`. |

### Conversions and arithmetic

| Header and API | Contract |
|---|---|
| `microutil/conversion.hpp` — `checked_cast(value,out)`, `saturate_cast<To>(value)` | Check or clamp integer conversions. Same type restrictions as saturation arithmetic. |
| `microutil/checked.hpp` — `checked_div(a,b,out)`, `checked_negate(value,out)` | Reject division by zero and unrepresentable results. Division truncates toward zero. |
| `microutil/checked.hpp` — `checked_mul_add(a,b,c,out)` | Both the product and the sum must fit, even if cancellation would bring the sum back into range. |
| `microutil/numeric.hpp` — `unsigned_abs(value)`, `abs_diff(a,b)` | Return the corresponding unsigned magnitude or distance for non-bool integers, including signed extrema. |

### Byte order

`<microutil/endian.hpp>` uses fixed-extent byte spans with eight-bit bytes. Check
dynamic buffer lengths before creating spans. Alignment of the encoded
integer is irrelevant. The API does not provide volatile MMIO access.

- `load_le<T>` and `load_be<T>` read exactly sizeof(T) bytes into an unsigned T.
- `store_le(bytes,value)` and `store_be(bytes,value)` write exactly sizeof(T) bytes.
- `host_to_le` and `host_to_be` exchange native and wire representations on uniform-endian targets.
- `load_u24_le`, `load_u24_be` and `load_i24_be` decode three bytes into 32-bit results. The signed form sign-extends bit 23.

### Counters and circular indices

`<microutil/counter.hpp>` works entirely on unsigned values. No clock is read.

- `elapsed(now,start)` subtracts modulo the type's range. `has_elapsed(now,start,interval)` compares that result to the interval. Sample within one full period.
- `counter_before(a,b)` and `counter_after(a,b)` require separations below half a period for meaningful ordering. Equal or exactly half-period differences return false both ways.
- `next_index<Capacity>(index)` requires positive compile-time capacity. `previous_index(index,capacity)`, `advance_index(index,amount,capacity)` and `circular_distance(from,to,capacity)` require all positions below capacity. Advance accepts multiple laps. Distance is forward and zero at equal positions.

### Scaling and rounding

`<microutil/scaling.hpp>` uses unsigned counts. Unless a saturation policy is specified, unchecked divisors and multiples must
be positive. No operation needs a wider integer type.

- `round_div` and `div_round_nearest` round to nearest with ties upward.
- `round_down_multiple` and `round_up_multiple` require representable results. Use `checked_align_up` if rounding up might overflow.
- `integer_sqrt` returns the floor of the square root.
- `checked_mul_div(a,b,divisor,out)` rejects zero divisors and overflowing final quotients. Intermediate overflow is handled using binary long division. `mul_div` saturates an overflowing quotient or a zero divisor. Both round down.
- `scale_range(value,in_low,in_high,first,last)` requires increasing input endpoints. It clamps outside inputs and rounds toward the first output, including for descending outputs.

The embedded suite checks maximum-width fields, signed minima, empty ranges,
unaligned byte slices, counter rollover, half-period ambiguity and wide
scaling. It compares every pair of eight-bit factors against wider arithmetic
for six divisors. The arithmetic suite checks all signed and unsigned eight-bit
operand pairs and selected 16-, 32- and 64-bit boundaries.

## Extended embedded contracts

### Timers and counters

In `microutil/counter.hpp`, `elapsed_bits<Bits>` and `has_elapsed_bits<Bits>` mask a
sample difference to the hardware width. `extend_counter<Bits>(previous,sample)`
adds this modular difference to the wider previous count, wrapping at the
width of that unsigned accumulator. Seed with a known epoch or initial sample.
Read strictly before a full hardware lap and serialize concurrent updates.
`elapsed_modulo` and the three-argument `elapsed_down` require samples in
[0, period). For a timer counting through zero, period equals reload plus
one. The two-argument `elapsed_down` uses the full type period.
`counter_delta` returns a signed difference for true displacements below
half the period. It cannot disambiguate a half-period displacement.

`microutil/timing.hpp` takes nonnegative 64-bit quantities. All frequencies use hertz.
`ticks_to_ns`, `ticks_to_us` and `ticks_to_ms` truncate by default.
`ns_to_ticks`, `us_to_ticks` and `ms_to_ticks` round upward so short timeouts
remain nonzero. These functions accept an explicit `rounding_mode`.
`frequency_to_period` and `period_to_frequency` use nanosecond units and
nearest rounding by default. Supply a positive units-per-second argument for
other units. Zero frequency, zero period or an overflowing result returns
UINT64_MAX. `frequency_error_ppm(actual,target)` returns signed nearest ppm,
positive for a fast clock. A zero target or positive overflow gives INT64_MAX.

### Serialization

`microutil/endian.hpp` provides `load_le_n<T,N>`, `load_be_n<T,N>`,
`store_le_n<N>` and `store_be_n<N>` on fixed spans of one through sizeof(T)
octets. Reads zero-extend. Writes retain the low N octets.
`load_i24_le` complements the signed big-endian decoder.
`store_i24_le`, `store_i24_be`, `store_u24_le` and `store_u24_be` write the
low three bytes, including the two's-complement representation for signed samples.
`checked_load_le`, `checked_load_be`, `checked_store_le` and `checked_store_be`
operate on the leading sizeof(T) bytes of a dynamic span. They return true
before any read or write if the span is short. Trailing bytes are untouched.

### Checked operations and rounding

`checked_size_bytes<T>` now validates the original integral count before
conversion to size_t. Negative counts, unrepresentable counts and multiplication
overflow leave out unchanged. Field positions and widths use uintmax_t so a
wide positive index retains its value on 32-bit systems.

| Header | Functions and behavior |
|---|---|
| `microutil/scaling.hpp` | `checked_mul_div` accepts a final `rounding_mode` of `toward_zero`, `toward_negative_infinity`, `toward_positive_infinity` or `nearest` (ties away from zero). `checked_mul_div_ceil` and `checked_mul_div_nearest` reject zero divisors and overflow including rounding carry. |
| `microutil/checked_ops.hpp` | `checked_ceil_div`, `checked_round_div` and `checked_round_up_multiple` reject zero divisors or multiples and overflow. |
| `microutil/checked_ops.hpp` | `checked_abs` rejects an unrepresentable magnitude. `checked_shift_left` rejects out-of-width counts and discarded bits. `checked_bit_ceil` maps zero to one and checks representability. |
| `microutil/checked_ops.hpp` | `checked_sum` and `checked_product` process in order with empty identities zero and one. Any intermediate overflow fails. |
| `microutil/checked_ops.hpp` | `checked_offset(index,stride,base,capacity,out)` requires a representable base plus index times stride strictly below capacity. |
| `microutil/checked_ops.hpp` | `checked_field_insert` rejects invalid or empty fields and discarded data. `checked_sign_extend` rejects zero or excessively wide fields. |

### Mask and address calculations

`microutil/bit_field.hpp` provides `is_contiguous_mask` for one nonempty run of set bits,
`mask_offset` for the trailing zero count (type width for zero), `mask_width`
for population count and `is_one_hot` for exactly one set bit.
`field_extract_masked(value,mask)` and `field_prepare(mask,field)` return zero
on invalid masks. `field_insert_masked(value,mask,field)` leaves the original
value unchanged for invalid masks. Both preparation and insertion truncate
to field width. `set_bits`, `clear_bits` and `toggle_bits` return modified copies.

`microutil/boundary.hpp` uses unsigned counts. `classify_ranges` returns
`range_relation::invalid`, `disjoint` or `overlapping`. `range_contains`
requires two valid nonempty ranges. `is_power_of_two_aligned` rejects zero
and non-power-of-two sizes. `checked_align_range` and `cache_line_range`
write the containing aligned start and byte length to distinct references.
Empty, wrapping, unrepresentable or zero-size requests fail without writes.
Cache line sizes must also be powers of two. No hardware operations occur.

`page_index`, `page_offset`, `pages_required`, `bytes_until_boundary` and
`crosses_boundary` require positive page size. A page-aligned address has a
full page remaining. A transfer ending exactly at the next boundary fits.
Page counts assume an aligned starting point.

### Integer mathematics and types

- `microutil/integer.hpp` exposes `std::midpoint`. `bits_required`, `bytes_required`,
  `integer_log2_floor` and `integer_log2_ceil` return zero for zero.
  `bits_for_count` counts address bits for values from zero through count minus one.
- `round_to_multiple` rounds nearest with ties up and saturates on zero or
  overflow. `saturating_abs` maps the signed minimum to the maximum.
  `mul_div_signed` supports all rounding modes, truncates by default, clamps
  overflow and returns the maximum on zero divisor. `scale_range_signed`
  accepts increasing input bounds and either output order. It clamps input
  and rounds toward the first output even across the full signed range.
- `microutil/type_utils.hpp` provides `type_bit_width` (value bits), `complete_type`,
  `is_complete_type`, `dependent_false_v` and `enum_in_range` for an inclusive
  contiguous enumeration interval. Gaps in enumerators are not detected.
- `microutil/etl.hpp` exposes ETL-backed `smallest_uint_t<Max>`, `smallest_int_t<Min,Max>`,
  `uint_for_bits_t<Bits>` (1–64) and `index_type_t<Capacity>` (positive capacity).
  Indices represent the last slot, which may be narrower than the count itself.

The contracts and properties suites cover the conversion matrix, checked
failure preservation, wide rounding, signed extrema, counter and mask
boundaries, all standard wire widths, unaligned partial samples and wider
reference scaling. The 64-bit randomized oracle requires compiler support
for a 128-bit unsigned integer.


### Draft C++29 bit dispatch

With `__cpp_lib_bitops` at least 202606L, `shl` and `shr` call their standard
counterparts. Integral counts other than bool remain supported. Character
counts are converted to signed or unsigned integer types preserving their
range. At 202607L the four permutation wrappers also dispatch to `std`.
Length validation precedes native `bit_repeat`. Both feature levels retain
the unsigned value constraints and constexpr, noexcept interface.


## Version values

`microutil::semantic_version` stores three unsigned 16-bit version components.
Comparisons order the components by major, minor, then patch. The legacy
`number()` encoding uses two decimal digits each for minor and patch, so both
must be below 100 when using that encoding. Project-specific prerelease labels
and version strings are provided by each library's version API.

### CRC checksums

Include `<microutil/crc.hpp>` directly or use the core umbrella. All operations
are C++20 `constexpr` and `noexcept`. The [CRC catalogue](https://reveng.sourceforge.io/crc-catalogue/all.htm)
check values below use the nine ASCII octets of `123456789`.

| Preset in `microutil::crc` | Check |
|---|---|
| `crc8_smbus<>` | F4 |
| `crc16_arc<>` | BB3D |
| `crc16_ccitt_false<>` (IBM-3740) | 29B1 |
| `crc32_iso_hdlc<>` | CBF43926 |
| `crc32c<>` (Castagnoli) | E3069283 |
| `crc64_ecma_182<>` | 6C40DF5F0B497347 |

~~~cpp
#include <microutil/crc.hpp>

using crc = microutil::crc::crc32c<microutil::crc::strategy::nibble>;
constexpr std::uint8_t payload[]{0x00, 0x80, 0xff};
constexpr auto checksum = crc::compute(payload);

crc stream;
stream.update(std::span{payload}.first(1));
stream.update(std::span{payload}.subspan(1));
const auto result = stream.value(); // equals checksum
stream.reset();
~~~

Both `compute` and `update` borrow a span of const `std::byte` or `std::uint8_t`
for the call. Empty chunks do nothing. Construction and `reset()` restore the
initial register. `value()` finalizes a copy, so subsequent updates continue
the original stream. Results are integers. Apply the protocol's wire byte
order separately.

For custom profiles use
`calculator<T, Polynomial, Initial, ReflectInput, ReflectOutput, XorOut, Mode>`.
Choose an unsigned 8-, 16-, 32- or 64-bit register. Give the polynomial in
normal form without the leading term, even for reflected profiles. Input
reflection reverses each octet. Output reflection reverses the register
before the final XOR, including for empty input.

Each instance holds one register. Default `strategy::bitwise` performs eight
steps per octet without a table. `strategy::nibble` uses two lookups in 16
entries and `strategy::byte` uses one lookup in 256 entries. Tables are
compile-time constants shared per specialization, with one register per
entry. All modes take linear time and allocate no heap memory. Hardware
selection remains in microHAL.
