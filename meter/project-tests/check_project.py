"""Check that the MPLAB X project builds the full current firmware source set."""
from pathlib import Path
import xml.etree.ElementTree as ET
ROOT=Path(__file__).resolve().parents[2]
PROJECT=ROOT/'meter/firmware/lcr_meter.X'
r=ET.parse(PROJECT/'nbproject/configurations.xml').getroot()
source_folder=r.find("./logicalFolder/logicalFolder[@name='SourceFiles']")
actual={(PROJECT/p.text).resolve() for p in source_folder.findall('itemPath')}
make=(ROOT/'meter/firmware/Makefile').read_text()
sources=next(line.split(':=',1)[1].split() for line in make.splitlines() if line.startswith('SOURCES :='))
expected={(ROOT/'meter/firmware'/p).resolve() for p in sources}
assert actual==expected,(actual-expected,expected-actual)
assert all(p.is_file() for p in actual)
confs=r.findall('./confs/conf')
assert len(confs)==1
conf=confs[0]
assert conf.findtext('./toolsSet/targetDevice')=='PIC24FJ64GA002'
assert conf.findtext('./toolsSet/platformTool')=='snap'
assert conf.findtext('./toolsSet/languageToolchain')=='XC16'
assert conf.findtext('./toolsSet/languageToolchainVersion')=='2.10'
props={p.get('key'):p.get('value') for p in conf.findall('./C30/property')}
assert props['optimization-level']=='1'
assert set(props['preprocessor-macros'].split(';'))=={
    'LCR_ANALOG_CONFIGURED=1','LCR_METER_SHUNT_OHMS=1000.0f','LCR_BOARD_OPEN_COMPENSATION=1'}
includes={(PROJECT/p).resolve() for p in props['extra-include-directories'].split(';')}
assert includes=={ROOT/p for p in ['meter','platform','acquisition','measurement','firmware','display']}
top=(PROJECT/'Makefile').read_text()
assert '-msmall-data' in top and '-std=c99' in top
ns={'p':'http://www.netbeans.org/ns/project/1','m':'http://www.netbeans.org/ns/make-project/1'}
p=ET.parse(PROJECT/'nbproject/project.xml').getroot()
assert p.findtext('p:type',namespaces=ns)=='com.microchip.mplab.nbide.embedded.makeproject'
assert p.findtext('p:configuration/m:data/m:name',namespaces=ns)=='lcr_meter.X'
print(f'MPLAB X project verified: {len(actual)} current source files, SNAP, XC16 2.10, enabled board profile.')
