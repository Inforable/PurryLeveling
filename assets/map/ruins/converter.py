import xml.etree.ElementTree as ET

# Read the original TMX file
tree = ET.parse('assets/map/ruins/level1.tmx')
root = tree.getroot()

# Update the map size
root.set('width', '33')

# Process each layer
for layer in root.findall('layer'):
    layer.set('width', '33')
    data = layer.find('data')
    # Split into rows, trim last column in each row
    rows = [r for r in data.text.strip().splitlines()]
    new_rows = []
    for row in rows:
        cols = [c for c in row.split(',') if c != '']
        # Remove the last column
        trimmed = cols[:-1]
        new_rows.append(','.join(trimmed) + ',')
    data.text = '\n'.join(new_rows) + '\n'

# Write out the new TMX
tree.write('level1_33x23.tmx', encoding='UTF-8', xml_declaration=True)

# Display the resulting file path
print("Saved trimmed map to /mnt/data/level1_33x23.tmx")
