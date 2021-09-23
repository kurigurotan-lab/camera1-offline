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
