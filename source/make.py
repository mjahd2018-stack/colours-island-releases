"""يملأ بيانات الإصدار والقيم في الصفحة. الاستعمال: python3 make.py <الإصدار> <الحجم> <مدة الشرح>"""
import sys,re
v,z,i=sys.argv[1:4]
s=open('page.src',encoding='utf8').read()
for a,b in {'@APK':'https://github.com/mjahd2018-stack/colours-island-releases/raw/main/colours-island.apk','@VER':v,'@SIZE':z,'@IV':i,'@PT':'31'}.items(): s=s.replace(a,b)
open('index.html','w',encoding='utf8').write(s)
