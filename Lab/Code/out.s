.data
_prompt: .asciiz "Enter an integer:"
_ret: .asciiz "\n"
.globl main
.text

read:
  li $v0, 4
  la $a0, _prompt
  syscall
  li $v0, 5
  syscall
  jr $ra

write:
  li $v0, 1
  syscall
  li $v0, 4
  la $a0, _ret
  syscall
  move $v0, $0
  jr $ra

fact:
   addi $s8, $sp, 8
   addi $sp, $sp, -36
   lw $t1, 0($s8)
   sw $t1, -12($s8)
   li $t1, 0
   sw $t1, -16($s8)
   lw $t1, -12($s8)
   lw $t2, -16($s8)
   ble $t1, $t2, label1
   j label2
label1:
   li $t1, 1
   sw $t1, -20($s8)
   move $v0, $t1
   jal $ra
   j label3
label2:
   lw $t1, 0($s8)
   sw $t1, -24($s8)
   lw $t1, 0($s8)
   sw $t1, -28($s8)
   li $t1, 1
   sw $t1, -32($s8)
   lw $t1, -28($s8)
   lw $t2, -32($s8)
   sub $t0, $t1, $t2
   sw $t0, -36($s8)
   addi $sp, $sp, -4
   sw $t0, 0($sp)
   addi $sp, $sp, -4
   sw $ra, 0($sp)
   addi $sp, $sp, -4
   sw $s8, 0($sp)
   jal fact
   addi $sp, $s8, -8
   lw $s8, 0($sp)
   addi $sp, $sp, 4
   lw $ra, 0($sp)
   addi $sp, $sp, 4
   move $t1, $v0
   sw $t1, -40($s8)
   lw $t1, -24($s8)
   lw $t2, -40($s8)
   mul $t0, $t1, $t2
   sw $t0, -44($s8)
   move $v0, $t0
   jal $ra
label3:
isqrt:
   addi $s8, $sp, 8
   addi $sp, $sp, -92
   li $t1, 0
   sw $t1, -12($s8)
   lw $t1, -12($s8)
   sw $t1, -16($s8)
label4:
   lw $t1, -16($s8)
   sw $t1, -20($s8)
   lw $t1, 0($s8)
   sw $t1, -24($s8)
   lw $t1, -20($s8)
   lw $t2, -24($s8)
   blt $t1, $t2, label5
   j label6
label5:
   lw $t1, -16($s8)
   sw $t1, -28($s8)
   lw $t1, -16($s8)
   sw $t1, -32($s8)
   lw $t1, -28($s8)
   lw $t2, -32($s8)
   mul $t0, $t1, $t2
   sw $t0, -36($s8)
   lw $t1, 0($s8)
   sw $t1, -40($s8)
   lw $t1, -36($s8)
   lw $t2, -40($s8)
   ble $t1, $t2, label9
   j label8
label9:
   lw $t1, -16($s8)
   sw $t1, -44($s8)
   li $t1, 1
   sw $t1, -48($s8)
   lw $t1, -44($s8)
   lw $t2, -48($s8)
   add $t0, $t1, $t2
   sw $t0, -52($s8)
   lw $t1, -16($s8)
   sw $t1, -56($s8)
   li $t1, 1
   sw $t1, -60($s8)
   lw $t1, -56($s8)
   lw $t2, -60($s8)
   add $t0, $t1, $t2
   sw $t0, -64($s8)
   lw $t1, -52($s8)
   lw $t2, -64($s8)
   mul $t0, $t1, $t2
   sw $t0, -68($s8)
   lw $t1, 0($s8)
   sw $t1, -72($s8)
   lw $t1, -68($s8)
   lw $t2, -72($s8)
   bgt $t1, $t2, label7
   j label8
label7:
   lw $t1, -16($s8)
   sw $t1, -76($s8)
   move $v0, $t1
   jal $ra
label8:
   lw $t1, -16($s8)
   sw $t1, -80($s8)
   li $t1, 1
   sw $t1, -84($s8)
   lw $t1, -80($s8)
   lw $t2, -84($s8)
   add $t0, $t1, $t2
   sw $t0, -88($s8)
   move $t1, $t0
   sw $t1, -16($s8)
   move $t1, $t0
   sw $t1, -92($s8)
   j label4
label6:
   li $t1, 1
   sw $t1, -96($s8)
   li $t1, 0
   lw $t2, -96($s8)
   sub $t0, $t1, $t2
   sw $t0, -100($s8)
   move $v0, $t0
   jal $ra
mod:
   addi $s8, $sp, 8
   addi $sp, $sp, -28
   lw $t1, 0($s8)
   sw $t1, -12($s8)
   lw $t1, 0($s8)
   sw $t1, -16($s8)
   lw $t1, 4($s8)
   sw $t1, -20($s8)
   lw $t1, -16($s8)
   lw $t2, -20($s8)
   div $t1, $t2
   mflo $t0
   sw $t0, -24($s8)
   lw $t1, 4($s8)
   sw $t1, -28($s8)
   lw $t1, -24($s8)
   lw $t2, -28($s8)
   mul $t0, $t1, $t2
   sw $t0, -32($s8)
   lw $t1, -12($s8)
   lw $t2, -32($s8)
   sub $t0, $t1, $t2
   sw $t0, -36($s8)
   move $v0, $t0
   jal $ra
main:
   move $s8, $sp
   addi $sp, $sp, -4752
   li $t1, 1331
   sw $t1, -4($s8)
   lw $t1, -4($s8)
   sw $t1, -8($s8)
   li $t1, 1217
   sw $t1, -12($s8)
   lw $t1, -12($s8)
   sw $t1, -16($s8)
   li $t1, 22121
   sw $t1, -20($s8)
   li $t1, 0
   lw $t2, -20($s8)
   sub $t0, $t1, $t2
   sw $t0, -24($s8)
   move $t1, $t0
   sw $t1, -28($s8)
   li $t1, 5
   sw $t1, -32($s8)
   lw $t1, -32($s8)
   sw $t1, -36($s8)
   lw $t1, -16($s8)
   sw $t1, -40($s8)
   li $t1, 7
   sw $t1, -44($s8)
   lw $t1, -40($s8)
   lw $t2, -44($s8)
   mul $t0, $t1, $t2
   sw $t0, -48($s8)
   lw $t1, -8($s8)
   sw $t1, -52($s8)
   lw $t1, -48($s8)
   lw $t2, -52($s8)
   div $t1, $t2
   mflo $t0
   sw $t0, -56($s8)
   li $t1, 1990
   sw $t1, -60($s8)
   li $t1, 9
   sw $t1, -64($s8)
   li $t1, 10
   sw $t1, -68($s8)
   lw $t1, -64($s8)
   lw $t2, -68($s8)
   mul $t0, $t1, $t2
   sw $t0, -72($s8)
   lw $t1, -60($s8)
   lw $t2, -72($s8)
   add $t0, $t1, $t2
   sw $t0, -76($s8)
   lw $t1, -16($s8)
   sw $t1, -80($s8)
   li $t1, 23
   sw $t1, -84($s8)
   lw $t1, -80($s8)
   lw $t2, -84($s8)
   add $t0, $t1, $t2
   sw $t0, -88($s8)
   lw $t1, -76($s8)
   lw $t2, -88($s8)
   div $t1, $t2
   mflo $t0
   sw $t0, -92($s8)
   lw $t1, -56($s8)
   lw $t2, -92($s8)
   add $t0, $t1, $t2
   sw $t0, -96($s8)
   move $t1, $t0
   sw $t1, -100($s8)
   li $t1, 2000
   sw $t1, -104($s8)
   li $t1, 1
   sw $t1, -108($s8)
   lw $t1, -104($s8)
   lw $t2, -108($s8)
   sub $t0, $t1, $t2
   sw $t0, -112($s8)
   li $t1, 10
   sw $t1, -116($s8)
   lw $t1, -112($s8)
   lw $t2, -116($s8)
   mul $t0, $t1, $t2
   sw $t0, -120($s8)
   lw $t1, -16($s8)
   sw $t1, -124($s8)
   li $t1, 2
   sw $t1, -128($s8)
   li $t1, 10
   sw $t1, -132($s8)
   lw $t1, -128($s8)
   lw $t2, -132($s8)
   mul $t0, $t1, $t2
   sw $t0, -136($s8)
   lw $t1, -124($s8)
   lw $t2, -136($s8)
   add $t0, $t1, $t2
   sw $t0, -140($s8)
   li $t1, 3
   sw $t1, -144($s8)
   lw $t1, -140($s8)
   lw $t2, -144($s8)
   add $t0, $t1, $t2
   sw $t0, -148($s8)
   lw $t1, -120($s8)
   lw $t2, -148($s8)
   div $t1, $t2
   mflo $t0
   sw $t0, -152($s8)
   move $t1, $t0
   sw $t1, -156($s8)
   li $t1, 0
   sw $t1, -160($s8)
   lw $t1, -160($s8)
   sw $t1, -164($s8)
   li $t1, 0
   sw $t1, -168($s8)
   lw $t1, -168($s8)
   sw $t1, -172($s8)
   li $t1, 0
   sw $t1, -176($s8)
   lw $t1, -176($s8)
   sw $t1, -180($s8)
label10:
   lw $t1, -164($s8)
   sw $t1, -4184($s8)
   addi $sp, $sp, -4
   lw $t0, -16($s8)
   sw $t0, 0($sp)
   addi $sp, $sp, -4
   sw $ra, 0($sp)
   addi $sp, $sp, -4
   sw $s8, 0($sp)
   jal isqrt
   addi $sp, $s8, -8
   lw $s8, 0($sp)
   addi $sp, $sp, 4
   lw $ra, 0($sp)
   addi $sp, $sp, 4
   move $t1, $v0
   sw $t1, -4188($s8)
   addi $sp, $sp, -4
   sw $t1, 0($sp)
   addi $sp, $sp, -4
   sw $ra, 0($sp)
   addi $sp, $sp, -4
   sw $s8, 0($sp)
   jal isqrt
   addi $sp, $s8, -8
   lw $s8, 0($sp)
   addi $sp, $sp, 4
   lw $ra, 0($sp)
   addi $sp, $sp, 4
   move $t1, $v0
   sw $t1, -4192($s8)
   addi $sp, $sp, -4
   sw $t1, 0($sp)
   addi $sp, $sp, -4
   sw $ra, 0($sp)
   addi $sp, $sp, -4
   sw $s8, 0($sp)
   jal fact
   addi $sp, $s8, -8
   lw $s8, 0($sp)
   addi $sp, $sp, 4
   lw $ra, 0($sp)
   addi $sp, $sp, 4
   move $t1, $v0
   sw $t1, -4196($s8)
   lw $t1, -4184($s8)
   lw $t2, -4196($s8)
   blt $t1, $t2, label11
   j label12
label11:
   li $t1, 4
   sw $t1, -4200($s8)
   addi $sp, $sp, -4
   sw $t1, 0($sp)
   addi $sp, $sp, -4
   lw $t0, -164($s8)
   sw $t0, 0($sp)
   addi $sp, $sp, -4
   sw $ra, 0($sp)
   addi $sp, $sp, -4
   sw $s8, 0($sp)
   jal mod
   addi $sp, $s8, -8
   lw $s8, 0($sp)
   addi $sp, $sp, 4
   lw $ra, 0($sp)
   addi $sp, $sp, 4
   move $t1, $v0
   sw $t1, -4204($s8)
   addi $sp, $sp, -4
   sw $t1, 0($sp)
   addi $sp, $sp, -4
   sw $ra, 0($sp)
   addi $sp, $sp, -4
   sw $s8, 0($sp)
   jal fact
   addi $sp, $s8, -8
   lw $s8, 0($sp)
   addi $sp, $sp, 4
   lw $ra, 0($sp)
   addi $sp, $sp, 4
   move $t1, $v0
   sw $t1, -4208($s8)
   lw $t1, -164($s8)
   sw $t1, -4212($s8)
   li $t1, 4
   lw $t2, -4212($s8)
   mul $t0, $t1, $t2
   sw $t0, -4216($s8)
   addi $t2, $s8, -4180
   lw $t1, -4216($s8)
   add $t0, $t1, $t2
   sw $t0, -4220($s8)
   lw $t1, -4208($s8)
   lw $t0, -4220($s8)
   sw $t1, 0($t0)
   lw $t1, -4208($s8)
   sw $t1, -4224($s8)
   lw $t1, -164($s8)
   sw $t1, -4228($s8)
   lw $t1, -164($s8)
   sw $t1, -4232($s8)
   li $t1, 4
   sw $t1, -4236($s8)
   lw $t1, -4232($s8)
   lw $t2, -4236($s8)
   div $t1, $t2
   mflo $t0
   sw $t0, -4240($s8)
   li $t1, 4
   sw $t1, -4244($s8)
   lw $t1, -4240($s8)
   lw $t2, -4244($s8)
   mul $t0, $t1, $t2
   sw $t0, -4248($s8)
   lw $t1, -4228($s8)
   lw $t2, -4248($s8)
   add $t0, $t1, $t2
   sw $t0, -4252($s8)
   move $t1, $t0
   sw $t1, -8($s8)
   move $t1, $t0
   sw $t1, -4256($s8)
   lw $t1, -8($s8)
   sw $t1, -4260($s8)
   lw $t1, -164($s8)
   sw $t1, -4264($s8)
   li $t1, 4
   sw $t1, -4268($s8)
   lw $t1, -4264($s8)
   lw $t2, -4268($s8)
   div $t1, $t2
   mflo $t0
   sw $t0, -4272($s8)
   li $t1, 4
   sw $t1, -4276($s8)
   lw $t1, -4272($s8)
   lw $t2, -4276($s8)
   mul $t0, $t1, $t2
   sw $t0, -4280($s8)
   lw $t1, -4260($s8)
   lw $t2, -4280($s8)
   add $t0, $t1, $t2
   sw $t0, -4284($s8)
   move $t1, $t0
   sw $t1, -8($s8)
   move $t1, $t0
   sw $t1, -4288($s8)
   lw $t1, -8($s8)
   sw $t1, -4292($s8)
   lw $t1, -164($s8)
   sw $t1, -4296($s8)
   li $t1, 4
   sw $t1, -4300($s8)
   lw $t1, -4296($s8)
   lw $t2, -4300($s8)
   div $t1, $t2
   mflo $t0
   sw $t0, -4304($s8)
   li $t1, 4
   sw $t1, -4308($s8)
   lw $t1, -4304($s8)
   lw $t2, -4308($s8)
   mul $t0, $t1, $t2
   sw $t0, -4312($s8)
   lw $t1, -4292($s8)
   lw $t2, -4312($s8)
   add $t0, $t1, $t2
   sw $t0, -4316($s8)
   move $t1, $t0
   sw $t1, -8($s8)
   move $t1, $t0
   sw $t1, -4320($s8)
   lw $t1, -8($s8)
   sw $t1, -4324($s8)
   lw $t1, -164($s8)
   sw $t1, -4328($s8)
   li $t1, 4
   sw $t1, -4332($s8)
   lw $t1, -4328($s8)
   lw $t2, -4332($s8)
   div $t1, $t2
   mflo $t0
   sw $t0, -4336($s8)
   li $t1, 4
   sw $t1, -4340($s8)
   lw $t1, -4336($s8)
   lw $t2, -4340($s8)
   mul $t0, $t1, $t2
   sw $t0, -4344($s8)
   lw $t1, -4324($s8)
   lw $t2, -4344($s8)
   add $t0, $t1, $t2
   sw $t0, -4348($s8)
   move $t1, $t0
   sw $t1, -8($s8)
   move $t1, $t0
   sw $t1, -4352($s8)
label13:
   lw $t1, -28($s8)
   sw $t1, -4356($s8)
   lw $t1, -36($s8)
   sw $t1, -4360($s8)
   lw $t1, -36($s8)
   sw $t1, -4364($s8)
   lw $t1, -4360($s8)
   lw $t2, -4364($s8)
   mul $t0, $t1, $t2
   sw $t0, -4368($s8)
   lw $t1, -36($s8)
   sw $t1, -4372($s8)
   lw $t1, -4368($s8)
   lw $t2, -4372($s8)
   mul $t0, $t1, $t2
   sw $t0, -4376($s8)
   lw $t1, -4356($s8)
   lw $t2, -4376($s8)
   blt $t1, $t2, label14
   j label15
label14:
   li $t1, 10
   sw $t1, -4380($s8)
   addi $sp, $sp, -4
   sw $t1, 0($sp)
   addi $sp, $sp, -4
   lw $t0, -8($s8)
   sw $t0, 0($sp)
   addi $sp, $sp, -4
   sw $ra, 0($sp)
   addi $sp, $sp, -4
   sw $s8, 0($sp)
   jal mod
   addi $sp, $s8, -8
   lw $s8, 0($sp)
   addi $sp, $sp, 4
   lw $ra, 0($sp)
   addi $sp, $sp, 4
   move $t1, $v0
   sw $t1, -4384($s8)
   li $t1, 10
   sw $t1, -4388($s8)
   lw $t1, -4384($s8)
   lw $t2, -4388($s8)
   add $t0, $t1, $t2
   sw $t0, -4392($s8)
   lw $t1, -28($s8)
   sw $t1, -4396($s8)
   lw $t1, -4392($s8)
   lw $t2, -4396($s8)
   add $t0, $t1, $t2
   sw $t0, -4400($s8)
   li $t1, 1
   sw $t1, -4404($s8)
   lw $t1, -4400($s8)
   lw $t2, -4404($s8)
   add $t0, $t1, $t2
   sw $t0, -4408($s8)
   lw $t1, -100($s8)
   sw $t1, -4412($s8)
   lw $t1, -4408($s8)
   lw $t2, -4412($s8)
   add $t0, $t1, $t2
   sw $t0, -4416($s8)
   lw $t1, -156($s8)
   sw $t1, -4420($s8)
   lw $t1, -4416($s8)
   lw $t2, -4420($s8)
   sub $t0, $t1, $t2
   sw $t0, -4424($s8)
   move $t1, $t0
   sw $t1, -28($s8)
   move $t1, $t0
   sw $t1, -4428($s8)
   j label13
label15:
   lw $t1, -28($s8)
   sw $t1, -4432($s8)
   addi $sp, $sp, -4
   lw $t0, -28($s8)
   sw $t0, 0($sp)
   addi $sp, $sp, -4
   sw $ra, 0($sp)
   addi $sp, $sp, -4
   sw $s8, 0($sp)
   jal isqrt
   addi $sp, $s8, -8
   lw $s8, 0($sp)
   addi $sp, $sp, 4
   lw $ra, 0($sp)
   addi $sp, $sp, 4
   move $t1, $v0
   sw $t1, -4436($s8)
   li $t1, 10
   sw $t1, -4440($s8)
   addi $sp, $sp, -4
   sw $t1, 0($sp)
   addi $sp, $sp, -4
   lw $t0, -4436($s8)
   sw $t0, 0($sp)
   addi $sp, $sp, -4
   sw $ra, 0($sp)
   addi $sp, $sp, -4
   sw $s8, 0($sp)
   jal mod
   addi $sp, $s8, -8
   lw $s8, 0($sp)
   addi $sp, $sp, 4
   lw $ra, 0($sp)
   addi $sp, $sp, 4
   move $t1, $v0
   sw $t1, -4444($s8)
   addi $sp, $sp, -4
   sw $t1, 0($sp)
   addi $sp, $sp, -4
   sw $ra, 0($sp)
   addi $sp, $sp, -4
   sw $s8, 0($sp)
   jal fact
   addi $sp, $s8, -8
   lw $s8, 0($sp)
   addi $sp, $sp, 4
   lw $ra, 0($sp)
   addi $sp, $sp, 4
   move $t1, $v0
   sw $t1, -4448($s8)
   lw $t1, -4432($s8)
   lw $t2, -4448($s8)
   add $t0, $t1, $t2
   sw $t0, -4452($s8)
   move $t1, $t0
   sw $t1, -28($s8)
   move $t1, $t0
   sw $t1, -4456($s8)
   lw $t1, -164($s8)
   sw $t1, -4460($s8)
   li $t1, 1
   sw $t1, -4464($s8)
   lw $t1, -4460($s8)
   lw $t2, -4464($s8)
   add $t0, $t1, $t2
   sw $t0, -4468($s8)
   move $t1, $t0
   sw $t1, -164($s8)
   move $t1, $t0
   sw $t1, -4472($s8)
   j label10
label12:
   li $t1, 0
   sw $t1, -4476($s8)
   lw $t1, -4476($s8)
   sw $t1, -164($s8)
   lw $t1, -4476($s8)
   sw $t1, -4480($s8)
label16:
   lw $t1, -164($s8)
   sw $t1, -4484($s8)
   li $t1, 10
   sw $t1, -4488($s8)
   lw $t1, -4484($s8)
   lw $t2, -4488($s8)
   blt $t1, $t2, label17
   j label18
label17:
   li $t1, 0
   sw $t1, -4492($s8)
   lw $t1, -4492($s8)
   sw $t1, -172($s8)
   lw $t1, -4492($s8)
   sw $t1, -4496($s8)
label19:
   lw $t1, -172($s8)
   sw $t1, -4500($s8)
   li $t1, 10
   sw $t1, -4504($s8)
   lw $t1, -4500($s8)
   lw $t2, -4504($s8)
   blt $t1, $t2, label20
   j label21
label20:
   lw $t1, -164($s8)
   sw $t1, -4508($s8)
   li $t1, 0
   sw $t1, -4512($s8)
   lw $t1, -4508($s8)
   lw $t2, -4512($s8)
   beq $t1, $t2, label24
   j label23
label24:
   lw $t1, -172($s8)
   sw $t1, -4516($s8)
   li $t1, 0
   sw $t1, -4520($s8)
   lw $t1, -4516($s8)
   lw $t2, -4520($s8)
   beq $t1, $t2, label22
   j label23
label22:
   li $t1, 1
   sw $t1, -4524($s8)
   lw $t1, -4524($s8)
   sw $t1, -180($s8)
   lw $t1, -4524($s8)
   sw $t1, -4528($s8)
   j label25
label23:
   li $t1, 0
   sw $t1, -4532($s8)
   lw $t1, -4532($s8)
   sw $t1, -180($s8)
   lw $t1, -4532($s8)
   sw $t1, -4536($s8)
label25:
label26:
   lw $t1, -180($s8)
   sw $t1, -4540($s8)
   li $t1, 10
   sw $t1, -4544($s8)
   lw $t1, -4540($s8)
   lw $t2, -4544($s8)
   blt $t1, $t2, label27
   j label28
label27:
   lw $t1, -36($s8)
   sw $t1, -4548($s8)
   lw $t1, -164($s8)
   sw $t1, -4552($s8)
   li $t1, 10
   sw $t1, -4556($s8)
   lw $t1, -4552($s8)
   lw $t2, -4556($s8)
   mul $t0, $t1, $t2
   sw $t0, -4560($s8)
   li $t1, 10
   sw $t1, -4564($s8)
   lw $t1, -4560($s8)
   lw $t2, -4564($s8)
   mul $t0, $t1, $t2
   sw $t0, -4568($s8)
   lw $t1, -172($s8)
   sw $t1, -4572($s8)
   li $t1, 10
   sw $t1, -4576($s8)
   lw $t1, -4572($s8)
   lw $t2, -4576($s8)
   mul $t0, $t1, $t2
   sw $t0, -4580($s8)
   lw $t1, -4568($s8)
   lw $t2, -4580($s8)
   add $t0, $t1, $t2
   sw $t0, -4584($s8)
   lw $t1, -180($s8)
   sw $t1, -4588($s8)
   lw $t1, -4584($s8)
   lw $t2, -4588($s8)
   add $t0, $t1, $t2
   sw $t0, -4592($s8)
   li $t1, 4
   lw $t2, -4592($s8)
   mul $t0, $t1, $t2
   sw $t0, -4596($s8)
   addi $t2, $s8, -4180
   lw $t1, -4596($s8)
   add $t0, $t1, $t2
   sw $t0, -4600($s8)
   lw $t1, -4600($s8)
   lw $t0, 0($t1)
   sw $t0, -4604($s8)
   lw $t1, -4548($s8)
   lw $t2, -4604($s8)
   add $t0, $t1, $t2
   sw $t0, -4608($s8)
   lw $t1, -164($s8)
   sw $t1, -4612($s8)
   li $t1, 10
   sw $t1, -4616($s8)
   lw $t1, -4612($s8)
   lw $t2, -4616($s8)
   mul $t0, $t1, $t2
   sw $t0, -4620($s8)
   li $t1, 10
   sw $t1, -4624($s8)
   lw $t1, -4620($s8)
   lw $t2, -4624($s8)
   mul $t0, $t1, $t2
   sw $t0, -4628($s8)
   lw $t1, -172($s8)
   sw $t1, -4632($s8)
   li $t1, 10
   sw $t1, -4636($s8)
   lw $t1, -4632($s8)
   lw $t2, -4636($s8)
   mul $t0, $t1, $t2
   sw $t0, -4640($s8)
   lw $t1, -4628($s8)
   lw $t2, -4640($s8)
   add $t0, $t1, $t2
   sw $t0, -4644($s8)
   lw $t1, -180($s8)
   sw $t1, -4648($s8)
   lw $t1, -4644($s8)
   lw $t2, -4648($s8)
   add $t0, $t1, $t2
   sw $t0, -4652($s8)
   li $t1, 1
   sw $t1, -4656($s8)
   lw $t1, -4652($s8)
   lw $t2, -4656($s8)
   sub $t0, $t1, $t2
   sw $t0, -4660($s8)
   li $t1, 4
   lw $t2, -4660($s8)
   mul $t0, $t1, $t2
   sw $t0, -4664($s8)
   addi $t2, $s8, -4180
   lw $t1, -4664($s8)
   add $t0, $t1, $t2
   sw $t0, -4668($s8)
   lw $t1, -4668($s8)
   lw $t0, 0($t1)
   sw $t0, -4672($s8)
   lw $t1, -4608($s8)
   lw $t2, -4672($s8)
   sub $t0, $t1, $t2
   sw $t0, -4676($s8)
   move $t1, $t0
   sw $t1, -36($s8)
   move $t1, $t0
   sw $t1, -4680($s8)
   lw $t1, -180($s8)
   sw $t1, -4684($s8)
   li $t1, 1
   sw $t1, -4688($s8)
   lw $t1, -4684($s8)
   lw $t2, -4688($s8)
   add $t0, $t1, $t2
   sw $t0, -4692($s8)
   move $t1, $t0
   sw $t1, -180($s8)
   move $t1, $t0
   sw $t1, -4696($s8)
   j label26
label28:
   lw $t1, -172($s8)
   sw $t1, -4700($s8)
   li $t1, 1
   sw $t1, -4704($s8)
   lw $t1, -4700($s8)
   lw $t2, -4704($s8)
   add $t0, $t1, $t2
   sw $t0, -4708($s8)
   move $t1, $t0
   sw $t1, -172($s8)
   move $t1, $t0
   sw $t1, -4712($s8)
   j label19
label21:
   lw $t1, -164($s8)
   sw $t1, -4716($s8)
   li $t1, 1
   sw $t1, -4720($s8)
   lw $t1, -4716($s8)
   lw $t2, -4720($s8)
   add $t0, $t1, $t2
   sw $t0, -4724($s8)
   move $t1, $t0
   sw $t1, -164($s8)
   move $t1, $t0
   sw $t1, -4728($s8)
   j label16
label18:
   lw $t1, -36($s8)
   sw $t1, -4732($s8)
   lw $t1, -28($s8)
   sw $t1, -4736($s8)
   lw $t1, -4732($s8)
   lw $t2, -4736($s8)
   add $t0, $t1, $t2
   sw $t0, -4740($s8)
   move $t1, $t0
   sw $t1, -164($s8)
   move $t1, $t0
   sw $t1, -4744($s8)
   lw $t2, -164($s8)
   move $a0, $t2
   addi $sp, $sp, -4
   sw $ra, 0($sp)
   addi $sp, $sp, -4
   sw $s8, 0($sp)
   jal write
   lw $s8, 0($sp)
   addi $sp, $sp, 4
   lw $ra, 0($sp)
   addi $sp, $sp, 4
   move $v0, $0
   li $t1, 0
   sw $t1, -4748($s8)
   li $t1, 0
   sw $t1, -4752($s8)
   move $v0, $t1
   jal $ra
