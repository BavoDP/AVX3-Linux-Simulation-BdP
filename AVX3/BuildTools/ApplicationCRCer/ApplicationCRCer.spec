# -*- mode: python ; coding: utf-8 -*-

block_cipher = None

app_name = "ApplicationCRCer"

a = Analysis( [f'Source\\{app_name}.py'],
              binaries=[],
              datas=[],
              hiddenimports=[],
              hookspath=[],
              runtime_hooks=[],
              excludes=[],
              win_no_prefer_redirects=False,
              win_private_assemblies=False,
              cipher=block_cipher,
              noarchive=False )

pyz = PYZ( a.pure,
           a.zipped_data,
           cipher=block_cipher )

exe = EXE( pyz,
           a.scripts,
           a.binaries,
           a.zipfiles,
           a.datas,
           [],
           name=app_name,
           debug=False,
           bootloader_ignore_signals=False,
           strip=False,
           upx=True,
           upx_exclude=[],
           runtime_tmpdir=None,
           console=True , icon='..\\..\\Platform\\Common\\Images\\HamiltonJetLogoModern.ico',
           version=f'Source\\Generated\\ExeVersionInfo.txt',
           manifest=f'Source\\Generated\\ExeManifest.xml' )
