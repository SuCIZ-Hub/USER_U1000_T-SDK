#coding=utf-8
from django.shortcuts import render
from django.http import HttpResponse
from random import randint
from django.contrib.auth import authenticate,login

from .forms import LoginForm,KeysForm,RegForm
from .tdog import shieldPC
from .comutils import getNettime

def register(request):
    if request.method=="POST":
        user_form=RegForm(request.POST)
        keys_form=KeysForm(request.POST)
        if user_form.is_valid() and keys_form.is_valid():
            new_user=user_form.save(commit=False)
            new_user.set_password(user_form.cleaned_data['password'])
            new_user.save()
            new_keys=keys_form.save(commit=False)
            new_keys.user=new_user
            new_keys.save()
            return render(request,'regOK.html')
        else:
            return HttpResponse('对不起，您未注册成功，请返回重试！')
    else:
        user_form=RegForm()
        keys_form=KeysForm()
        return render(request,'register.html',{'userform':user_form,'keysform':keys_form})

def userLogin(request):
    if request.method=="POST":
        login_form=LoginForm(request.POST)
        if  login_form.is_valid():
            cd =login_form.cleaned_data
            user=authenticate(username=cd['username'],password=cd['password'])
            if user:
                key1 = user.userkeys.key1
                key2 = user.userkeys.key2
                key3 = user.userkeys.key3
                key4 = user.userkeys.key4
                encrypt = (cd["encrypt"])

                nettime = int (getNettime () / 60)
                enc = shieldPC (nettime, key1, key2, key3, key4)
                print (">>>>>")
                print (nettime)
                print (enc)
                print (encrypt)
                if encrypt != 'undefined' and int (encrypt) == enc:
                    #login(request, user)
                    return render(request,'ok.html')
        return render(request,'error.html')
    if request.method=="GET":
        login_form=LoginForm()
        return render(request,"main.html",{"form":login_form})

def getRandom(request):
    nRand=randint(-2**31,2**31)
    print (nRand)
    request.session["lockrand"]=nRand
    return  HttpResponse(nRand)
