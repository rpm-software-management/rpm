Name: reflink
Version: 1
Release: %{rel}
License: GPL
Group: Testing
Summary: Testing replacement of partially changed files
BuildArch: noarch

%description

%install
mkdir -p %{buildroot}/opt/reflink
cd %{buildroot}/opt/reflink

# Unchanged across releases
yes unchanged | head -c 524288 > same

# Different in every release, too little in common to keep a clone
yes "release %{rel}" | head -c 32768 > rewritten

# Too small to clone, emptied in 4th release.
case %{rel} in
    4) : > empty;;
    *) echo "release %{rel}" > empty;;
esac

# Changed in the middle, then grown and shrunk
case %{rel} in
    1|2) size=1048576;;
    3) size=1572864;;
    *) size=393216;;
esac
yes changing | head -c ${size} > big
echo "release %{rel}" | dd of=big bs=1 seek=300000 conv=notrunc status=none
ln big biglink

%files
/opt/reflink
