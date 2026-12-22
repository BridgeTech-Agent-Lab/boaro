# BoarO Firmware Hub identity

BoarO uses the project prefix `FM-1_7265`. Development builds report
`FM-1_726500`. Release builds use the compact version encoding
`FM-1_7265MmPP`: one digit for major, one for minor, and two digits for the
patch. For example, v1.1.4 reports `FM-1_72651104`.

The compact form keeps the identity within Firmware Hub's documented
three-to-eight-digit limit after `FM-1_` while preserving the release version
needed for Hub verification. CI applies this encoding to the pinned
fm1-base packager before building; runtime behavior is unchanged.
