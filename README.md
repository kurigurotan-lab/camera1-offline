# camera1 offline
Offline analysis programs for the fiber camera 1 created by H. Katagiri on Sep 19, 2021.The analysis includes the calibrations.

gitlab address: https://gitlab.com/fiber-compton/camera1-offline

# how to clone
[katagiri@heag05 tmp]$ git clone git@gitlab.com:fiber-compton/camera1-offline.git

Enter passphrase for key '/users/katagiri/.ssh/id_rsa':

remote: Enumerating objects: 220, done.

remote: Counting objects: 100% (220/220), done.

remote: Compressing objects: 100% (185/185), done.

remote: Total 220 (delta 30), reused 217 (delta 30), pack-reused 0

Receiving objects: 100% (220/220), 61.60 MiB | 11.99 MiB/s, done.

Resolving deltas: 100% (30/30), done.

Before doing this, you need to put your SSH public key at the gitlab size on your account. To do that, see the followings:

https://docs.gitlab.com/ee/gitlab-basics/create-your-ssh-keys.html

Copy and paste ~/.ssh/id_rsa.pub on SSH Keys of User Settings at gitlab.

# directory structure
[katagiri@heag05 camera1-offline]$ ls -1

ana/    <- offline analysis after calibration

calib/    <- calibration programs

doc/     <- various documents

README.md    <- this file

# latest pptx manual
internally shared at
https://ibarakiuniversity-my.sharepoint.com/:p:/r/personal/katagiri_vc_ibaraki_ac_jp/Documents/%E7%A0%94%E7%A9%B6%E5%AE%A4/%E7%A0%94%E7%A9%B6/%E3%82%AC%E3%83%B3%E3%83%9E%E3%82%A2%E3%82%A4/%E3%83%95%E3%82%A1%E3%82%A4%E3%83%90%E3%83%BC%E3%82%B3%E3%83%B3%E3%83%97%E3%83%88%E3%83%B3%E3%82%AB%E3%83%A1%E3%83%A9/%E3%83%97%E3%83%AD%E3%83%88%E3%82%BF%E3%82%A4%E3%83%97%E3%82%AB%E3%83%A1%E3%83%A9/1%E5%8F%B7%E6%A9%9F/%E3%82%AA%E3%83%95%E3%83%A9%E3%82%A4%E3%83%B3%E8%A7%A3%E6%9E%90/fiber_camera1_offline_manual.pptx?d=wc5f749e4725e4937aae1af1cfa21af92&csf=1&web=1&e=dA1xq4

When the file is finalized, I will upload it to the gitlab.